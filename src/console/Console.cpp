#include "Console.h"

#include <algorithm>
#include <climits>
#include <exception>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "Affichage.h"
#include "Regnes.h"
#include "board/Manuscrit.h"
#include "cards/Carte.h"
#include "engine/Partie.h"
#include "players/Joueur.h"
#include "players/Tybor.h"
#include "scoring/Objectif.h"

namespace {

// Levée quand le joueur tape "q" ou que l'entrée se termine : remonte jusqu'à Console::lancer pour quitter proprement.
class Abandon : public std::exception {};

// Une option de pioche proposée au joueur : carte visible (index) ou sommet du paquet (face cachée).
struct Choix {
    TypePioche type;
    bool sommet;
    int index;
    std::string libelle;
};

std::string lireLigne(std::istream& in) {
    std::string ligne;
    if (!std::getline(in, ligne))
        throw Abandon();
    while (!ligne.empty() && (ligne.back() == '\r' || ligne.back() == ' '))
        ligne.pop_back();
    size_t debut = 0;
    while (debut < ligne.size() && ligne[debut] == ' ')
        ++debut;
    ligne = ligne.substr(debut);
    if (ligne == "q" || ligne == "Q")
        throw Abandon();
    return ligne;
}

int lireEntier(std::istream& in, std::ostream& out, const std::string& question, const int min, const int max) {
    while (true) {
        out << question << " [q pour quitter]\n> " << std::flush;
        const std::string ligne = lireLigne(in);
        try {
            size_t lu = 0;
            const int valeur = std::stoi(ligne, &lu);
            if (lu == ligne.size() && valeur >= min && valeur <= max)
                return valeur;
        } catch (const std::exception&) {
        }
        out << "Je n'ai pas compris : tapez un nombre entre " << min << " et " << max << ".\n";
    }
}

void attendre(std::istream& in, std::ostream& out, const std::string& message) {
    out << message << "\n> " << std::flush;
    lireLigne(in);
}

// Fait défiler l'écran pour que le joueur suivant ne voie pas la main ni l'objectif secret du précédent.
void masquerEcran(std::ostream& out) {
    out << std::string(40, '\n');
}

std::string nomType(const TypePioche type) {
    return type == TypePioche::RESSOURCE ? "ressources" : "dorures";
}

std::string abreviationRegne(const Resource r) {
    return r == Resource::AUCUNE ? "???" : getInfoRegne(r).abreviation;
}

// Liste les cases où la carte peut être posée : on ne teste que la boîte englobante du manuscrit élargie
// d'une case (une nouvelle carte touche forcément en diagonale une carte existante), de haut en bas (y décroissant).
std::vector<std::pair<int, int>> emplacementsPossibles(const Manuscrit& manuscrit, const Carte& carte, const bool recto) {
    std::vector<std::pair<int, int>> emplacements;
    const auto& grille = manuscrit.getGrille();
    if (grille.empty())
        return emplacements;

    int minX = INT_MAX;
    int maxX = INT_MIN;
    int minY = INT_MAX;
    int maxY = INT_MIN;
    for (const auto& [coords, placement] : grille) {
        minX = std::min(minX, coords.first);
        maxX = std::max(maxX, coords.first);
        minY = std::min(minY, coords.second);
        maxY = std::max(maxY, coords.second);
    }

    for (int y = maxY + 1; y >= minY - 1; --y) {
        for (int x = minX - 1; x <= maxX + 1; ++x) {
            if (manuscrit.peutPoser(carte, recto, x, y))
                emplacements.emplace_back(x, y);
        }
    }
    return emplacements;
}

void afficherObjectifsCommuns(std::ostream& out, const Partie& partie) {
    out << "Les objectifs communs :\n";
    int numero = 1;
    for (const Objectif* objectif : partie.getObjectifsCommuns()) {
        out << "  [" << numero++ << "] ";
        Affichage::afficherObjectif(out, *objectif);
    }
}

void afficherScores(std::ostream& out, const Partie& partie) {
    out << "Les scores :";
    for (int i = 0; i < partie.getNbJoueurs(); ++i)
        out << (i == 0 ? " " : " | ") << partie.getJoueur(i).getNom() << " " << partie.getJoueur(i).getScore();
    for (int i = 0; i < partie.getNbAdversaires(); ++i)
        out << " | " << partie.getAdversaire(i).getNom() << " " << partie.getAdversaire(i).getScore();
    out << '\n';
}

void afficherEtat(std::ostream& out, const Partie& partie) {
    const Joueur& joueur = partie.getJoueurCourant();

    out << "\n\nC'est au tour de " << joueur.getNom() << " de jouer.\n";
    if (partie.isFinDeclenchee())
        out << "La fin de partie est declenchee : c'est le dernier tour.\n";
    afficherScores(out, partie);
    out << '\n';

    afficherObjectifsCommuns(out, partie);
    out << "Votre objectif secret :\n";
    for (const Objectif* objectif : joueur.getObjectifs()) {
        out << "  ";
        Affichage::afficherObjectif(out, *objectif);
    }

    out << "\nVotre manuscrit :\n";
    Affichage::afficherManuscrit(out, joueur.getManuscrit());
    Affichage::afficherInventaire(out, joueur.getManuscrit());

    out << "\nLes pioches :\n";
    Affichage::afficherPioches(out, partie.getPiocheRessource(), partie.getPiocheDorure());

    out << "\nVotre main :\n";
    Affichage::afficherMain(out, joueur.getMain());
    out << '\n';
    Affichage::afficherRappel(out);
}

// Après la fin d'un tour, chaque adversaire automatique décrit ce qu'il a fait (méthode virtuelle de Participant).
void afficherTourAdversaires(std::ostream& out, const Partie& partie) {
    for (int i = 0; i < partie.getNbAdversaires(); ++i) {
        const Participant& ia = partie.getAdversaire(i);
        out << '\n' << ia.getNom() << " a joue :\n" << ia.decrireDernierTour();
    }
}

// Phase de pose : si la combinaison carte/face n'a aucun emplacement valide, on ne fait rien et la phase
// reste POSE, ce qui redemande un choix à la boucle de Console::lancer.
void jouerPose(std::istream& in, std::ostream& out, Partie& partie) {
    const Joueur& joueur = partie.getJoueurCourant();
    const auto& main = joueur.getMain();
    if (main.empty())
        throw Abandon();

    const int carte = lireEntier(in, out, "\nQuelle carte voulez-vous poser (1 a " + std::to_string(main.size()) + ") ?", 1, static_cast<int>(main.size()));
    const int face = lireEntier(in, out, "De quel cote ? (1 = recto, 2 = verso)", 1, 2);
    const bool recto = (face == 1);

    const auto emplacements = emplacementsPossibles(joueur.getManuscrit(), *main[static_cast<size_t>(carte - 1)], recto);
    if (emplacements.empty()) {
        out << "Impossible de poser cette carte de ce cote (cout non rempli ou aucun coin libre).\n"
               "Choisissez une autre carte ou l'autre cote.\n";
        return;
    }

    out << "Vous pouvez la poser a ces endroits :\n";
    for (size_t i = 0; i < emplacements.size(); ++i)
        out << "  [" << i + 1 << "] x=" << emplacements[i].first << ", y=" << emplacements[i].second << '\n';

    const int choix = lireEntier(in, out, "A quel endroit (1 a " + std::to_string(emplacements.size()) + ") ?", 1,
                                 static_cast<int>(emplacements.size()));
    const auto [x, y] = emplacements[static_cast<size_t>(choix - 1)];

    try {
        partie.poser(carte - 1, recto, x, y);
        // Si les pioches sont vides, le tour se termine sans pioche : les adversaires ont joué
        if (partie.getPhase() != Phase::PIOCHE)
            afficherTourAdversaires(out, partie);
    } catch (const std::exception& erreur) {
        out << "Impossible de poser la carte : " << erreur.what() << '\n';
    }
}

// Toutes les pioches possibles ce tour-ci (cartes visibles + sommets) ; la liste vide signifie que les pioches sont épuisées.
std::vector<Choix> choixDePioche(const Partie& partie) {
    std::vector<Choix> choix;
    for (const TypePioche type : {TypePioche::RESSOURCE, TypePioche::DORURE}) {
        const Pioche& pioche = (type == TypePioche::RESSOURCE) ? partie.getPiocheRessource() : partie.getPiocheDorure();
        const int nbVisibles = static_cast<int>(pioche.getVisibles().size());
        for (int i = 0; i < nbVisibles; ++i)
            choix.push_back({type, false, i, "carte visible [" + std::to_string(i + 1) + "] de la pioche " + nomType(type)});
        if (const CartePiochable* sommet = pioche.getSommet()) {
            choix.push_back({type, true, 0,
                             "dessus de la pioche " + nomType(type) + " (face cachee, dos " + abreviationRegne(sommet->getRegne()) + ")"});
        }
    }
    return choix;
}

void jouerPioche(std::istream& in, std::ostream& out, Partie& partie) {
    out << "\nLes pioches :\n";
    Affichage::afficherPioches(out, partie.getPiocheRessource(), partie.getPiocheDorure());

    const std::vector<Choix> choix = choixDePioche(partie);
    if (choix.empty())
        throw Abandon();

    out << "\nQue voulez-vous piocher ?\n";
    for (size_t i = 0; i < choix.size(); ++i)
        out << "  [" << i + 1 << "] " << choix[i].libelle << '\n';

    const int numero = lireEntier(in, out, "Votre choix (1 a " + std::to_string(choix.size()) + ") ?", 1, static_cast<int>(choix.size()));
    const Choix& retenu = choix[static_cast<size_t>(numero - 1)];

    try {
        if (retenu.sommet)
            partie.piocherSommet(retenu.type);
        else
            partie.piocherVisible(retenu.type, retenu.index);
        afficherTourAdversaires(out, partie);
    } catch (const std::exception& erreur) {
        out << "Impossible de piocher : " << erreur.what() << '\n';
    }
}

std::vector<std::string> saisirJoueurs(std::istream& in, std::ostream& out, bool& tyborDifficile) {
    const int nombre = lireEntier(in, out, "Combien de joueurs ? (1 = solo contre Tybor, 2 a 4)", 1, 4);

    std::vector<std::string> noms;
    for (int i = 1; i <= nombre; ++i) {
        out << "Quel est le nom du joueur " << i << " ? (Entree = Joueur " << i << ")\n> " << std::flush;
        std::string nom = lireLigne(in);
        noms.push_back(nom.empty() ? "Joueur " + std::to_string(i) : nom);
    }

    tyborDifficile = false;
    if (nombre == 1) {
        const int difficulte = lireEntier(in, out, "Quelle difficulte pour Tybor ? (1 = normal, 2 = difficile)", 1, 2);
        tyborDifficile = (difficulte == 2);
    }
    return noms;
}

// Chaque joueur choisit la face de sa carte de départ et son objectif secret à tour de rôle, écran masqué entre deux.
void miseEnPlace(std::istream& in, std::ostream& out, Partie& partie) {
    for (int i = 0; i < partie.getNbJoueurs(); ++i) {
        const std::string& nom = partie.getJoueur(i).getNom();
        out << "\n" << nom << ", preparons votre jeu.\n";
        out << "Votre carte de depart :\n";
        Affichage::afficherCarte(out, partie.getCarteDepart(i), true);
        Affichage::afficherCarte(out, partie.getCarteDepart(i), false);
        const int face = lireEntier(in, out, "De quel cote voulez-vous la jouer ? (1 = recto, 2 = verso)", 1, 2);
        partie.choisirFaceDepart(i, face == 1);

        out << "\nChoisissez votre objectif secret parmi ces deux :\n";
        for (int choix = 0; choix < 2; ++choix) {
            out << "  [" << choix + 1 << "] ";
            Affichage::afficherObjectif(out, partie.getObjectifPropose(i, choix));
        }
        const int secret = lireEntier(in, out, "Lequel gardez-vous ? (1 ou 2)", 1, 2);
        partie.choisirObjectifSecret(i, secret - 1);

        if (partie.getNbJoueurs() > 1) {
            attendre(in, out, "Memorisez votre choix, appuyez sur Entree puis passez la main.");
            masquerEcran(out);
        }
    }
    partie.commencer();
}

// Départage (calculé par Partie) : plus de points d'objectifs en cas d'égalité, sinon victoire partagée.
// En solo, une égalité avec l'adversaire est comptée comme une défaite (voir Partie::isAdversaireBattu).
void afficherResultats(std::ostream& out, const Partie& partie) {
    out << "\n\nLa partie est terminee !\n\n";

    const auto& scores = partie.getScoresFinaux();
    for (int i = 0; i < partie.getNbJoueurs(); ++i) {
        const ScoreFinal& score = scores[static_cast<size_t>(i)];
        out << partie.getJoueur(i).getNom() << " : " << score.pointsPartie << " pts de partie + " << score.pointsObjectifs
            << " pts d'objectifs = " << score.total() << " pts\n";
    }

    // Mode solo : le gagnant est calculé par Partie
    if (partie.getNbAdversaires() > 0) {
        for (int i = 0; i < partie.getNbAdversaires(); ++i)
            out << partie.getAdversaire(i).getNom() << " : " << partie.getAdversaire(i).calculerScoreFinal() << " pts\n";
        out << '\n';
        const std::string nomIa = partie.getMeilleurAdversaire().getNom();
        if (partie.isAdversaireBattu())
            out << "Bravo " << partie.getJoueur(0).getNom() << ", vous avez battu " << nomIa << " !\n";
        else
            out << nomIa << " remporte la partie.\n";
        return;
    }

    out << "\nLe classement :\n";
    int rang = 1;
    for (const int index : partie.getClassement())
        out << "  " << rang++ << ". " << partie.getJoueur(index).getNom() << " (" << scores[static_cast<size_t>(index)].total() << " pts)\n";

    const std::vector<int> gagnants = partie.getGagnants();
    out << '\n';
    if (gagnants.size() == 1) {
        out << partie.getJoueur(gagnants.front()).getNom() << " remporte la partie !\n";
    } else {
        out << "Egalite, la victoire est partagee entre :";
        for (const int index : gagnants)
            out << " " << partie.getJoueur(index).getNom();
        out << '\n';
    }
}

// Nom du fichier de sauvegarde, le même que pour l'interface Qt
const std::string fichierSauvegarde = "sauvegarde.json";

// Au lancement : reprendre la partie sauvegardée ou en commencer une nouvelle.
// Renvoie la partie à jouer, que l'appelant doit détruire avec delete.
Partie* ouvrirPartie(std::istream& in, std::ostream& out) {
    if (Partie::sauvegardeExiste(fichierSauvegarde)) {
        out << "Une partie sauvegardee a ete trouvee.\n";
        const int choix = lireEntier(in, out, "Voulez-vous la reprendre ? (1 = reprendre, 2 = l'abandonner et commencer une nouvelle partie)", 1, 2);
        if (choix == 1) {
            try {
                // en solo, il faut redonner un Tybor à la partie (son score est dans la sauvegarde)
                Participant* adversaire = nullptr;
                if (Partie::sauvegardeEnSolo(fichierSauvegarde))
                    adversaire = new Tybor();
                return Partie::charger(fichierSauvegarde, adversaire);
            } catch (const std::exception& erreur) {
                out << "Impossible de reprendre la partie : " << erreur.what() << "\nOn commence une nouvelle partie.\n\n";
            }
        }
        Partie::supprimerSauvegarde(fichierSauvegarde);
    }

    bool tyborDifficile = false;
    const std::vector<std::string> noms = saisirJoueurs(in, out, tyborDifficile);

    // L'interface choisit l'adversaire du mode solo : pour une autre IA, changer seulement cette ligne
    Participant* adversaire = nullptr;
    if (noms.size() == 1)
        adversaire = new Tybor(tyborDifficile);
    return new Partie(noms, adversaire);   // Partie détruira l'adversaire
}

}

namespace Console {

// Boucle principale : pose puis pioche jusqu'à la phase TERMINEE. Flux injectés (in/out) pour rester testable.
void lancer(std::istream& in, std::ostream& out) {
    out << "Bienvenue dans Codex Naturalis !\n\n";
    Partie* partie = nullptr;
    try {
        partie = ouvrirPartie(in, out);
        out << '\n';
        Affichage::afficherLegende(out);
        if (partie->getPhase() == Phase::MISE_EN_PLACE) {
            miseEnPlace(in, out, *partie);
            partie->sauvegarder(fichierSauvegarde);   // la mise en place est faite : on peut déjà reprendre
            if (partie->getNbJoueurs() > 1) {
                masquerEcran(out);
                attendre(in, out, partie->getJoueurCourant().getNom() + " commence. Appuyez sur Entree.");
            }
        }

        while (partie->getPhase() != Phase::TERMINEE) {
            if (partie->getPhase() == Phase::POSE) {
                // début d'un tour : on sauvegarde pour pouvoir reprendre ici plus tard
                partie->sauvegarder(fichierSauvegarde);
                afficherEtat(out, *partie);
                jouerPose(in, out, *partie);
            } else if (partie->getPhase() == Phase::PIOCHE) {
                jouerPioche(in, out, *partie);
            } else {
                break;
            }
        }

        if (partie->getPhase() == Phase::TERMINEE) {
            Partie::supprimerSauvegarde(fichierSauvegarde);   // plus rien à reprendre
            afficherResultats(out, *partie);
        }
    } catch (const Abandon&) {
        out << "\nLa partie a ete interrompue.";
        if (Partie::sauvegardeExiste(fichierSauvegarde))
            out << " Elle est sauvegardee : vous pourrez la reprendre au prochain lancement.";
        out << '\n';
    } catch (const std::exception& erreur) {
        out << "\nErreur : " << erreur.what() << '\n';
    }
    delete partie;
}

}

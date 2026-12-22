// Tests du cœur du jeu (sans interface).
// Lancer depuis le dossier de build : ctest, ou ./tests/Codex_Tests (le dossier assets doit être à côté).
#include <iostream>
#include <string>
#include <vector>

#include "Types.h"
#include "board/Manuscrit.h"
#include "cards/Carte.h"
#include "engine/GameFactory.h"
#include "engine/Partie.h"
#include "players/Joueur.h"
#include "players/Tybor.h"

static int nbErreurs = 0;

// Affiche le résultat d'une vérification et compte les erreurs
static void verifier(bool condition, const std::string& message) {
    if (condition) {
        std::cout << "  ok     " << message << "\n";
    } else {
        std::cout << "  ERREUR " << message << "\n";
        nbErreurs++;
    }
}

// Cherche une carte ressource d'un règne donné
static const CartePiochable* trouverCarte(const std::vector<const CartePiochable*>& cartes, Resource regne, int numero) {
    int vues = 0;
    for (const CartePiochable* carte : cartes) {
        if (carte->getRegne() == regne) {
            if (vues == numero) return carte;
            vues++;
        }
    }
    return nullptr;
}

static void testPose(const std::vector<const CarteDepart*>& departs, const std::vector<const CartePiochable*>& ressources) {
    std::cout << "Pose d'une carte\n";
    Manuscrit m;
    m.poser(*departs[0], true, 0, 0);
    const CartePiochable* carte = ressources[0];

    // le verso d'une carte ressource a ses 4 coins libres
    verifier(m.peutPoser(*carte, false, 1, 1), "pose en diagonale de la carte de départ acceptée");
    verifier(!m.peutPoser(*carte, false, 0, 0), "pose sur une case déjà occupée refusée");
    verifier(!m.peutPoser(*carte, false, 1, 0), "pose à côté (pas en diagonale) refusée");
    verifier(!m.peutPoser(*carte, false, 3, 3), "pose loin du manuscrit refusée");
}

static void testRessourcesVisibles(const std::vector<const CarteDepart*>& departs, const std::vector<const CartePiochable*>& ressources) {
    std::cout << "Ressources visibles\n";
    Manuscrit m;
    m.poser(*departs[0], true, 0, 0);
    const int avant = m.compter(Resource::CHAMPIGNON);

    // le verso d'une carte a une ressource de son règne au centre, qui reste toujours visible
    const CartePiochable* champignon = trouverCarte(ressources, Resource::CHAMPIGNON, 0);
    verifier(champignon != nullptr, "une carte ressource champignon existe");
    if (champignon == nullptr) return;
    m.poser(*champignon, false, 1, 1);
    // la carte recouvre un coin de la carte de départ, qui peut cacher une ressource
    verifier(m.compter(Resource::CHAMPIGNON) >= avant, "le centre du verso compte comme ressource visible");
    verifier(m.getPlacement(1, 1).has_value(), "la carte posée est bien dans le manuscrit");
    verifier(m.getPlacement(1, 1)->ordre > m.getPlacement(0, 0)->ordre, "la carte posée est au-dessus de la carte de départ");
}

// Joue toujours le premier coup possible, pour finir une partie sans saisie
static bool jouerUnTour(Partie& partie) {
    const Joueur& joueur = partie.getJoueurCourant();
    std::vector<std::pair<int, int>> cases;
    for (const auto& [position, placement] : joueur.getManuscrit().getGrille()) {
        cases.push_back({position.first - 1, position.second - 1});
        cases.push_back({position.first - 1, position.second + 1});
        cases.push_back({position.first + 1, position.second - 1});
        cases.push_back({position.first + 1, position.second + 1});
    }
    bool pose = false;
    for (int i = 0; i < (int)joueur.getMain().size() && !pose; i++) {
        for (const auto& [x, y] : cases) {
            try {
                partie.poser(i, false, x, y);   // le verso se pose toujours (pas de coût)
                pose = true;
                break;
            } catch (const std::exception&) {
            }
        }
    }
    if (!pose) return false;
    if (partie.getPhase() != Phase::PIOCHE) return true;   // pioches vides : le tour est déjà fini
    // on pioche le dessus d'un paquet, ou une carte visible quand les paquets sont vides
    for (TypePioche type : {TypePioche::RESSOURCE, TypePioche::DORURE}) {
        try {
            partie.piocherSommet(type);
            return true;
        } catch (const std::exception&) {
        }
        for (int index = 0; index < 2; index++) {
            try {
                partie.piocherVisible(type, index);
                return true;
            } catch (const std::exception&) {
            }
        }
    }
    return false;
}

static void miseEnPlace(Partie& partie) {
    for (int i = 0; i < partie.getNbJoueurs(); i++) {
        partie.choisirFaceDepart(i, true);
        partie.choisirObjectifSecret(i, 0);
    }
    partie.commencer();
}

static void testPartieComplete() {
    std::cout << "Partie complète à 3 joueurs\n";
    Partie partie({"A", "B", "C"});
    miseEnPlace(partie);
    verifier(partie.getPhase() == Phase::POSE, "la partie commence par une pose");
    int tours = 0;
    while (partie.getPhase() != Phase::TERMINEE && tours < 300 && jouerUnTour(partie)) {
        tours++;
    }
    verifier(partie.getPhase() == Phase::TERMINEE, "la partie se termine (" + std::to_string(tours) + " tours)");
    if (partie.getPhase() == Phase::TERMINEE)
        verifier(partie.getClassement().size() == 3, "le classement contient les 3 joueurs");
}

static void testSoloTybor() {
    std::cout << "Mode solo contre Tybor\n";
    Partie partie({"A"}, new Tybor(true));
    verifier(partie.getAdversaire(0).getScore() == 4, "Tybor commence avec 4 points en difficile");
    miseEnPlace(partie);
    jouerUnTour(partie);
    verifier(partie.getIndexJoueurCourant() == 0, "après le tour de Tybor, c'est de nouveau au joueur");
}

static void testSauvegarde() {
    std::cout << "Sauvegarde et chargement\n";
    const std::string fichier = "test_sauvegarde.json";
    Partie partie({"A", "B"});
    miseEnPlace(partie);
    for (int i = 0; i < 5; i++) jouerUnTour(partie);
    partie.sauvegarder(fichier);

    Partie* rechargee = Partie::charger(fichier);
    verifier(rechargee->getIndexJoueurCourant() == partie.getIndexJoueurCourant(), "même joueur courant");
    verifier(rechargee->getJoueur(0).getScore() == partie.getJoueur(0).getScore(), "même score");
    verifier(rechargee->getJoueur(1).getManuscrit().getGrille().size() == partie.getJoueur(1).getManuscrit().getGrille().size(),
             "même nombre de cartes dans le manuscrit");
    verifier(rechargee->getPiocheRessource().getNbReserve() == partie.getPiocheRessource().getNbReserve(), "même pioche");
    delete rechargee;

    bool erreur = false;
    try {
        Partie::charger(fichier, new Tybor());   // une partie à 2 n'a pas d'adversaire
    } catch (const std::runtime_error&) {
        erreur = true;
    }
    verifier(erreur, "charger une partie multijoueur avec Tybor est refusé");
    Partie::supprimerSauvegarde(fichier);
    verifier(!Partie::sauvegardeExiste(fichier), "la sauvegarde est supprimée");
}

int main() {
    const std::vector<const CarteDepart*> departs = GameFactory::genererCartesDepart();
    const std::vector<const CartePiochable*> ressources = GameFactory::genererCartesRessources();

    testPose(departs, ressources);
    testRessourcesVisibles(departs, ressources);
    testPartieComplete();
    testSoloTybor();
    testSauvegarde();

    GameFactory::liberer(departs);
    GameFactory::liberer(ressources);

    std::cout << "\n" << nbErreurs << " erreur(s)\n";
    return nbErreurs == 0 ? 0 : 1;
}

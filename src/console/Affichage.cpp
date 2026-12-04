#include "Affichage.h"

#include <algorithm>
#include <map>
#include <ostream>
#include <string>
#include <vector>

#include "Types.h"
#include "board/Manuscrit.h"
#include "cards/Carte.h"
#include "cards/Coin.h"
#include "cards/Face.h"
#include "engine/Pioche.h"
#include "scoring/Objectif.h"

namespace {

// largeur intérieure d'un cadre : trois cadres côte à côte tiennent largement en 100 colonnes
constexpr size_t LARGEUR_CARTE = 21;
constexpr size_t PAR_LIGNE = 3;

using Bloc = std::vector<std::string>;

std::string nomRessource(const Resource r) {
    switch (r) {
        case Resource::VEGETAL:    return "VEG";
        case Resource::ANIMAL:     return "ANI";
        case Resource::CHAMPIGNON: return "CHA";
        case Resource::INSECTE:    return "INS";
        default:                   return "???";
    }
}

std::string nomObjet(const Object o) {
    switch (o) {
        case Object::PLUME:     return "PLU";
        case Object::ENCRIER:   return "ENC";
        case Object::PARCHEMIN: return "PAR";
        default:                return "???";
    }
}

// Complète avec des espaces jusqu'à la largeur n (ne tronque jamais).
std::string completer(const std::string& s, const size_t n) {
    return s.size() >= n ? s : s + std::string(n - s.size(), ' ');
}

std::string centrer(const std::string& s, const size_t n) {
    if (s.size() >= n) return s.substr(0, n);
    const size_t gauche = (n - s.size()) / 2;
    return std::string(gauche, ' ') + s + std::string(n - s.size() - gauche, ' ');
}

std::string texteCoin(const Coin& coin) {
    if (!coin.isVisible()) return "XXX";
    if (coin.getResource().has_value() && coin.getResource().value() != Resource::AUCUNE)
        return nomRessource(coin.getResource().value());
    if (coin.getObjet().has_value() && coin.getObjet().value() != Object::AUCUN)
        return nomObjet(coin.getObjet().value());
    return "...";
}

std::string typeCarte(const Carte& carte) {
    if (dynamic_cast<const CarteDorure*>(&carte)) return "Dorure";
    if (dynamic_cast<const CarteRessource*>(&carte)) return "Ressource";
    return "Depart";
}

std::string regneCarte(const Carte& carte) {
    if (const auto* piochable = dynamic_cast<const CartePiochable*>(&carte))
        return nomRessource(piochable->getRegne());
    return "";
}

std::string listeRessources(const std::vector<Resource>& ressources) {
    std::string texte;
    for (const Resource r : ressources) {
        if (r == Resource::AUCUNE) continue;
        if (!texte.empty()) texte += " ";
        texte += nomRessource(r);
    }
    return texte;
}

std::string texteCout(const std::vector<Resource>& cout) {
    std::map<Resource, int> quantites;
    for (const Resource r : cout)
        if (r != Resource::AUCUNE) quantites[r]++;
    if (quantites.empty()) return "";

    std::string texte = "Cout:";
    for (const auto& [ressource, nombre] : quantites)
        texte += " " + std::to_string(nombre) + nomRessource(ressource);
    return texte;
}

// Un coin est recouvert si la carte voisine en diagonale a été posée APRÈS celle-ci (ordre plus grand) ;
// repère : x vers la droite, y vers le haut, donc HG = (-1,+1), HD = (+1,+1), BG = (-1,-1), BD = (+1,-1).
bool coinRecouvert(const Manuscrit& manuscrit, const Placement& p, const PositionCoin pos) {
    int dx = 0;
    int dy = 0;
    switch (pos) {
        case PositionCoin::HG: dx = -1; dy = +1; break;
        case PositionCoin::HD: dx = +1; dy = +1; break;
        case PositionCoin::BG: dx = -1; dy = -1; break;
        case PositionCoin::BD: dx = +1; dy = -1; break;
    }
    const std::optional<Placement> voisin = manuscrit.getPlacement(p.x + dx, p.y + dy);
    return voisin.has_value() && voisin->ordre > p.ordre;
}

// "Ressource CHA", "Dorure ANI" ou "Depart".
std::string nomCarte(const Carte& carte) {
    const std::string regne = regneCarte(carte);
    return regne.empty() ? typeCarte(carte) : typeCarte(carte) + " " + regne;
}

// Dessine une face dans un cadre de 6 lignes ; manuscrit/placement ne sont fournis que pour une carte posée,
// afin de noter ### sur ses coins recouverts.
Bloc dessinerCarte(const Carte& carte, const bool recto, const Manuscrit* manuscrit = nullptr, const Placement* placement = nullptr) {
    const Face& face = recto ? carte.getRecto() : carte.getVerso();
    const std::string bord = "+" + std::string(LARGEUR_CARTE, '-') + "+";

    const auto coin = [&](const PositionCoin pos) {
        if (manuscrit != nullptr && placement != nullptr && coinRecouvert(*manuscrit, *placement, pos))
            return std::string("###");
        return texteCoin(face.getCoin(pos));
    };
    const auto ligneCoins = [&](const PositionCoin gauche, const PositionCoin droite) {
        return "|" + coin(gauche) + std::string(LARGEUR_CARTE - 6, ' ') + coin(droite) + "|";
    };

    // une seule ligne sous le titre : le coût (recto doré) et le centre (verso) ne se présentent jamais ensemble
    std::string detail = texteCout(face.getCout());
    const std::string centre = listeRessources(face.getCentre());
    if (detail.empty() && !centre.empty())
        detail = "Centre: " + centre;

    return {
        bord,
        ligneCoins(PositionCoin::HG, PositionCoin::HD),
        "|" + centrer(nomCarte(carte), LARGEUR_CARTE) + "|",
        "|" + centrer(detail, LARGEUR_CARTE) + "|",
        ligneCoins(PositionCoin::BG, PositionCoin::BD),
        bord
    };
}

Bloc avecTitre(const std::string& titre, Bloc bloc) {
    bloc.insert(bloc.begin(), titre);
    return bloc;
}

// Affiche des blocs de même hauteur côte à côte, PAR_LIGNE au maximum, avec une ligne vide entre deux rangées.
void afficherBlocs(std::ostream& out, const std::vector<Bloc>& blocs) {
    for (size_t debut = 0; debut < blocs.size(); debut += PAR_LIGNE) {
        if (debut > 0) out << '\n';
        const size_t fin = std::min(debut + PAR_LIGNE, blocs.size());
        for (size_t l = 0; l < blocs[debut].size(); ++l) {
            std::string ligne;
            for (size_t i = debut; i < fin; ++i) {
                // + 2 pour les bordures, + 2 pour l'espace entre colonnes
                ligne += completer(blocs[i][l], LARGEUR_CARTE + 4);
            }
            while (!ligne.empty() && ligne.back() == ' ') ligne.pop_back();
            out << ligne << '\n';
        }
    }
}

void afficherUnePioche(std::ostream& out, const std::string& nom, const Pioche& pioche) {
    out << nom << " :\n";

    const auto& visibles = pioche.getVisibles();
    if (visibles.empty())
        out << "  aucune carte visible\n";

    std::vector<Bloc> blocs;
    for (size_t i = 0; i < visibles.size(); ++i)
        blocs.push_back(avecTitre("[" + std::to_string(i + 1) + "]", dessinerCarte(*visibles[i], true)));
    afficherBlocs(out, blocs);

    // seul le dos (le règne) de la carte du dessus est connu
    if (const CartePiochable* sommet = pioche.getSommet()) {
        const int reste = pioche.getNbReserve();
        out << "  dessus de la pile : dos " << nomRessource(sommet->getRegne()) << ", " << reste
            << (reste > 1 ? " cartes restantes\n" : " carte restante\n");
    } else {
        out << "  la pile est vide\n";
    }
}

}

namespace Affichage {

void afficherCarte(std::ostream& out, const Carte& carte, const bool recto) {
    afficherBlocs(out, {avecTitre(recto ? "recto" : "verso", dessinerCarte(carte, recto))});
}

void afficherMain(std::ostream& out, const std::vector<const CartePiochable*>& main) {
    if (main.empty()) {
        out << "Vous n'avez plus de cartes en main.\n";
        return;
    }

    // seul le recto est dessiné, le verso est résumé sous le cadre
    std::vector<Bloc> blocs;
    for (size_t i = 0; i < main.size(); ++i) {
        Bloc bloc = avecTitre("[" + std::to_string(i + 1) + "] " + nomCarte(*main[i]), dessinerCarte(*main[i], true));
        bloc.push_back("verso : centre " + listeRessources(main[i]->getVerso().getCentre()));
        blocs.push_back(bloc);
    }
    afficherBlocs(out, blocs);
}

void afficherPioches(std::ostream& out, const Pioche& ressources, const Pioche& dorures) {
    afficherUnePioche(out, "Pioche ressources", ressources);
    out << '\n';
    afficherUnePioche(out, "Pioche dorures", dorures);
}

void afficherManuscrit(std::ostream& out, const Manuscrit& manuscrit) {
    const auto& grille = manuscrit.getGrille();
    if (grille.empty()) {
        out << "Votre manuscrit est vide.\n";
        return;
    }

    // Affichage en liste par ordre de pose (et non en grille 2D) : plus lisible dans une console.
    std::vector<Placement> placements;
    for (const auto& [coords, placement] : grille)
        placements.push_back(placement);
    std::sort(placements.begin(), placements.end(),
              [](const Placement& a, const Placement& b) { return a.ordre < b.ordre; });

    std::vector<Bloc> blocs;
    for (const Placement& p : placements) {
        const std::string titre = "#" + std::to_string(p.ordre + 1) + " en (" + std::to_string(p.x) + ","
                                  + std::to_string(p.y) + ") " + (p.recto ? "recto" : "verso");
        blocs.push_back(avecTitre(titre, dessinerCarte(*p.carte, p.recto, &manuscrit, &p)));
    }
    afficherBlocs(out, blocs);
}

void afficherInventaire(std::ostream& out, const Manuscrit& manuscrit) {
    out << "Ressources : "
        << "VEG " << manuscrit.compter(Resource::VEGETAL) << " | "
        << "ANI " << manuscrit.compter(Resource::ANIMAL) << " | "
        << "CHA " << manuscrit.compter(Resource::CHAMPIGNON) << " | "
        << "INS " << manuscrit.compter(Resource::INSECTE) << '\n';
    out << "Objets     : "
        << "PLU " << manuscrit.compter(Object::PLUME) << " | "
        << "ENC " << manuscrit.compter(Object::ENCRIER) << " | "
        << "PAR " << manuscrit.compter(Object::PARCHEMIN) << '\n';
}

void afficherObjectif(std::ostream& out, const Objectif& objectif) {
    const std::string points = std::to_string(objectif.getPoints()) + " pts";

    if (const auto* ressources = dynamic_cast<const ObjectifRessources*>(&objectif)) {
        out << points << " par lot de " << ressources->getQuantite() << " " << nomRessource(ressources->getRessource())
            << " visibles\n";
    } else if (const auto* objets = dynamic_cast<const ObjectifObjets*>(&objectif)) {
        const bool paire = objets->getObjets().size() == 2;
        out << points << (paire ? " par paire d'objets :" : " par lot d'objets differents :");
        for (const Object o : objets->getObjets())
            out << " " << nomObjet(o);
        out << '\n';
    } else if (const auto* motif = dynamic_cast<const ObjectifMotif*>(&objectif)) {
        // le motif est dessiné de haut en bas (y décroissant) pour respecter le repère du manuscrit
        out << points << " par motif (x vers la droite, y vers le haut) :\n";
        const auto& positions = motif->getPositions();
        const auto& regnes = motif->getRegnes();
        int minX = positions.front().first;
        int maxY = positions.front().second;
        int minY = maxY;
        for (const auto& [x, y] : positions) {
            minX = std::min(minX, x);
            maxY = std::max(maxY, y);
            minY = std::min(minY, y);
        }
        for (int y = maxY; y >= minY; --y) {
            std::string ligne;
            bool vide = true;
            for (size_t i = 0; i < positions.size(); ++i) {
                if (positions[i].second != y) continue;
                const size_t colonne = static_cast<size_t>(positions[i].first - minX) * 4;
                if (ligne.size() < colonne + 3) ligne.resize(colonne + 3, ' ');
                ligne.replace(colonne, 3, nomRessource(regnes[i]));
                vide = false;
            }
            if (!vide) out << "      " << ligne << '\n';
        }
    }
}

void afficherLegende(std::ostream& out) {
    out << "Comment lire les cartes :\n"
           "  XXX : pas de coin a cet endroit, on ne peut pas poser une carte par-dessus.\n"
           "  ... : coin libre mais vide, on peut le recouvrir.\n"
           "  ### : coin deja recouvert par une autre carte.\n"
           "  VEG, ANI, CHA, INS : les ressources (vegetal, animal, champignon, insecte).\n"
           "  PLU, ENC, PAR : les objets (plume, encrier, parchemin).\n"
           "  haut : le coin haut-gauche puis le coin haut-droit.\n"
           "  bas : le coin bas-gauche puis le coin bas-droit.\n";
}

void afficherRappel(std::ostream& out) {
    out << "Rappel : XXX pas de coin, ... vide, ### recouvert, VEG/ANI/CHA/INS ressources, PLU/ENC/PAR objets\n";
}

}

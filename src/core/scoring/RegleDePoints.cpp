#include "RegleDePoints.h"
#include "board/Manuscrit.h"

#include <array>

int PointsFixes::calculer(const Manuscrit& /*m*/, const Placement& /*p*/) const {
    return valeur;
}

// m.compter inclut déjà la carte qui vient d'être posée, comme le prévoit la règle du jeu.
int PointsParObjet::calculer(const Manuscrit& m, const Placement& /*p*/) const {
    return valeur * m.compter(objetCible);
}

// Les voisins sont les 4 cases en diagonale (repère x vers la droite, y vers le haut) : chaque voisin déjà posé a un coin recouvert par p.
int PointsParCoinRecouvert::calculer(const Manuscrit& m, const Placement& p) const {
    int nb = 0;
    for (const auto& [coords, coinCible] : Manuscrit::getVoisins(p)) {
        const std::optional<Placement> voisin = m.getPlacement(coords.first, coords.second);
        // seules les cartes posees avant recouvrent un coin
        if (voisin.has_value() && voisin->ordre < p.ordre) {
            nb++;
        }
    }
    return valeur * nb;
}
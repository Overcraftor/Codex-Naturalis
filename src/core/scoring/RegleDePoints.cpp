#include "RegleDePoints.h"
#include "board/Manuscrit.h"

#include <array>

int PointsFixes::calculer(const Manuscrit& /*m*/, const Placement& /*p*/) const {
    return valeur;
}

// m.compter compte aussi la carte qui vient d'être posée
int PointsParObjet::calculer(const Manuscrit& m, const Placement& /*p*/) const {
    return valeur * m.compter(objetCible);
}

// chaque voisin en diagonale déjà posé a un coin recouvert par la nouvelle carte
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
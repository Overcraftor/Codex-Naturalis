#pragma once

#include <cstddef>
#include <vector>

class Manuscrit;
class Objectif;

// Score d'un joueur en fin de partie ; les deux parts sont séparées pour pouvoir départager les égalités.
struct ScoreFinal {
    int pointsPartie = 0;
    int pointsObjectifs = 0;

    int total() const { return pointsPartie + pointsObjectifs; }
};

ScoreFinal calculerScoreFinal(int pointsPartie,
    const Manuscrit& manuscrit,
    const std::vector<const Objectif*>& objectifsCommuns,
    const Objectif* objectifSecret);

std::vector<std::size_t> determinerGagnants(const std::vector<ScoreFinal>& scores);

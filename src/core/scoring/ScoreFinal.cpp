#include "ScoreFinal.h"

#include "Objectif.h"

// les objectifs communs et secret sont comptés sur le manuscrit, en fin de partie
ScoreFinal calculerScoreFinal(const int pointsPartie,
                              const Manuscrit& manuscrit,
                              const std::vector<const Objectif*>& objectifsCommuns,
                              const Objectif* objectifSecret)
{
    ScoreFinal score;
    score.pointsPartie = pointsPartie;

    for (const Objectif* objectif : objectifsCommuns) {
        if (objectif != nullptr)
            score.pointsObjectifs += objectif->evaluer(manuscrit);
    }
    if (objectifSecret != nullptr)
        score.pointsObjectifs += objectifSecret->evaluer(manuscrit);

    return score;
}

// départage : meilleur total, puis plus de points d'objectifs, sinon égalité
std::vector<std::size_t> determinerGagnants(const std::vector<ScoreFinal>& scores)
{
    std::vector<std::size_t> gagnants;

    for (std::size_t i = 0; i < scores.size(); ++i) {
        if (gagnants.empty()) {
            gagnants.push_back(i);
            continue;
        }

        const ScoreFinal& meilleur = scores[gagnants.front()];
        const ScoreFinal& courant = scores[i];

        if (courant.total() > meilleur.total()
            || (courant.total() == meilleur.total() && courant.pointsObjectifs > meilleur.pointsObjectifs)) {
            gagnants.clear();
            gagnants.push_back(i);
        } else if (courant.total() == meilleur.total() && courant.pointsObjectifs == meilleur.pointsObjectifs) {
            gagnants.push_back(i);
        }
    }

    return gagnants;
}

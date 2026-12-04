#include "ScoreFinal.h"

#include "Objectif.h"

// Les objectifs communs et l'objectif secret s'évaluent sur le manuscrit du joueur ; ils ne comptent qu'en fin de partie.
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

// Départage : total le plus élevé, puis plus de points d'objectifs, sinon victoire partagée (plusieurs indices renvoyés).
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

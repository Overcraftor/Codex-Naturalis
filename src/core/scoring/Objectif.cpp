#include "Objectif.h"

#include <limits>
#include <set>

#include "board/Manuscrit.h"
#include "cards/Carte.h"

int ObjectifRessources::evaluer(const Manuscrit& m) const {
    const int totalResource = m.compter(ressource);
    const int nbLots = totalResource / quantite;

    return nbLots * points;
}

bool ObjectifRessources::correspondATybor(const CartePiochable& carte) const
{
    return carte.getRegne() == ressource;
}

int ObjectifObjets::evaluer(const Manuscrit& m) const {

    if (objets.empty())
        return 0;

    std::map<Object, int> required;
    for (Object o : objets)
        required[o]++;

    int nbLot = std::numeric_limits<int>::max();

    for (const auto& [obj, requiredQuantity] : required)
    {
        const int nbOwned = m.compter(obj);
        nbLot = std::min(nbLot, nbOwned / requiredQuantity);
    }

    return nbLot * points;
}

bool ObjectifObjets::correspondATybor(const CartePiochable& carte) const
{
    for (const Coin& coin : carte.getRecto().getCoins()) {
        if (coin.isVisible() && coin.getObjet().has_value()) {
            for (Object objRequis : objets) {
                if (coin.getObjet().value() == objRequis) {
                    return true;
                }
            }
        }
    }
    return false;
}

ObjectifMotif::ObjectifMotif(const int pts, std::vector<std::pair<int, int>> positionsRelatives,
                             std::vector<Resource> regne): Objectif(pts), offsets(std::move(positionsRelatives)), regnesCibles(std::move(regne))
{}

int ObjectifMotif::evaluer(const Manuscrit& m) const {
    int pointsGagnes = 0;
    const auto& grille = m.getGrille();
    std::set<std::pair<int, int>> used;

    for (const auto& [coords, placement] : grille)
    {
        const int x = coords.first;
        const int y = coords.second;

        bool motifValide = true;

        std::vector<std::pair<int, int>> cartesDuMotifEnCours;
        cartesDuMotifEnCours.reserve(offsets.size());

        for (size_t i = 0; i < offsets.size(); ++i) {
            std::pair posCible = {x + offsets[i].first, y + offsets[i].second};

            // s'il n'y a pas de carte à cet emplacement ou la carte est utilisée
            auto it = grille.find(posCible);
            if (it == grille.end() || used.count(posCible) > 0) {
                motifValide = false;
                break;
            }

            // bon regne ?
            const CartePiochable* carteP = dynamic_cast<const CartePiochable*>(it->second.carte);

            if (carteP == nullptr || carteP->getRegne() != regnesCibles[i]) {
                motifValide = false;
                break;
            }

            cartesDuMotifEnCours.push_back(posCible);
        }

        if (motifValide) {
            pointsGagnes += points;
            used.insert(cartesDuMotifEnCours.begin(), cartesDuMotifEnCours.end());
        }
    }

    return pointsGagnes;
}

bool ObjectifMotif::correspondATybor(const CartePiochable& carte) const
{
    if (regnesCibles.empty()) return false;

    // Recherche la couleur dominante du motif (celle présente au moins 2 fois)
    std::map<Resource, int> compte;
    Resource regneDominant = regnesCibles[0];
    int maxOcc = 0;

    for (Resource r : regnesCibles) {
        int nb = ++compte[r];
        if (nb > maxOcc) {
            maxOcc = nb;
            regneDominant = r;
        }
    }

    return carte.getRegne() == regneDominant;
}

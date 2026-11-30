#include "Tybor.h"
#include "engine/Pioche.h"
#include "cards/Carte.h"
#include "cards/Face.h"
#include "scoring/Objectif.h"
#include "board/Manuscrit.h"
#include <cstdlib>

Tybor::Tybor() : Participant("Tybor") {
    compteurRegnes[Resource::CHAMPIGNON] = 0;
    compteurRegnes[Resource::VEGETAL] = 0;
    compteurRegnes[Resource::ANIMAL] = 0;
    compteurRegnes[Resource::INSECTE] = 0;
}

int Tybor::getNbCartesRegne(Resource regne) const {
    auto it = compteurRegnes.find(regne);
    return (it != compteurRegnes.end()) ? it->second : 0;
}

int Tybor::choisirIndexCarteVisible(const std::vector<const CartePiochable*>& visibles) const {
    if (visibles.empty()) return -1;

    Manuscrit manuscritVide;
    Placement placementVide{};

    for (size_t i = 0; i < visibles.size(); ++i) {
        if (visibles[i] != nullptr) {
            int points = visibles[i]->getRecto().getPoints(manuscritVide, placementVide);
            if (points > 0) {
                return static_cast<int>(i);
            }
        }
    }
    return 0;
}

void Tybor::jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) {
    // Tybor choisit dans quelle pioche piocher (priorité aux Dorures, sinon Ressources)
    Pioche* piocheCible = nullptr;
    if (!piocheDorure.estVide()) {
        piocheCible = &piocheDorure;
    } else if (!piocheRessource.estVide()) {
        piocheCible = &piocheRessource;
    }

    if (!piocheCible) return; // Les deux pioches sont vides

    //Il sélectionne une carte visible et la retire
    const auto& visibles = piocheCible->getVisibles();
    int indexChoisi = choisirIndexCarteVisible(visibles);
    if (indexChoisi < 0) return;

    const CartePiochable* cartePrise = piocheCible->piocher(indexChoisi);
    if (!cartePrise) return;

    //Il conserve la carte dans sa collection et incrémente son compteur de règne
    cartesCollectees.push_back(cartePrise);
    Resource regne = cartePrise->getRegne();
    if (regne != Resource::AUCUNE) {
        compteurRegnes[regne]++;
    }

    //Il gagne de points immédiats
    Manuscrit manuscritVide;
    Placement placementVide{};
    int pointsCarte = cartePrise->getRecto().getPoints(manuscritVide, placementVide);
    if (pointsCarte > 0) {
        ajouterPoints(pointsCarte);
    }
}

int Tybor::calculerScoreFinal() const {
    int total = score;

    for (size_t i = 0; i < objectifs.size(); ++i) {
        const Objectif* obj = objectifs[i];
        if (obj != nullptr) {
            total += obj->evaluerTybor(static_cast<int>(cartesCollectees.size()));
        }
    }

    return total;
}
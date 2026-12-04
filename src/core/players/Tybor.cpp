#include "Tybor.h"
#include "engine/Pioche.h"
#include "cards/Carte.h"
#include "cards/Face.h"
#include "scoring/Objectif.h"

Tybor::Tybor(const bool modeDifficile) : Participant("Tybor") {
    // Tybor commence avec une carte ressource de chaque règne, face verso (règle du mode solo)
    compteurRegnes[Resource::CHAMPIGNON] = 1;
    compteurRegnes[Resource::VEGETAL] = 1;
    compteurRegnes[Resource::ANIMAL] = 1;
    compteurRegnes[Resource::INSECTE] = 1;

    // le mode difficile donne 4 points d'avance à Tybor
    if (modeDifficile) {
        ajouterPoints(4);
    }
}

int Tybor::getNbCartesRegne(const Resource regne) const {
    auto it = compteurRegnes.find(regne);
    return (it != compteurRegnes.end()) ? it->second : 0;
}

// Tybor n'a pas de manuscrit : ses "ressources" sont le nombre de cartes collectées par règne.
bool Tybor::possedeRessourcesPour(const Face& recto) const {
    std::map<Resource, int> coutRequis;
    for (Resource r : recto.getCout()) {
        coutRequis[r]++;
    }

    for (const auto& [regne, qte] : coutRequis) {
        if (getNbCartesRegne(regne) < qte) {
            return false;
        }
    }
    return true;
}

// Les objectifs de Tybor sont les objectifs communs de la partie.
bool Tybor::correspondAUnObjectifCommun(const CartePiochable& carte) const {
    for (const Objectif* obj : objectifs) {
        if (obj != nullptr && obj->favorise(carte)) {
            return true;
        }
    }
    return false;
}

// Applique à une colonne (une carte dorure + une carte ressource visibles) la règle de Tybor, par priorité décroissante.
void Tybor::resoudreColonne(size_t indexColonne, Pioche& piocheRessource, Pioche& piocheDorure) {
    const auto& visiblesDor = piocheDorure.getVisibles();
    const auto& visiblesRes = piocheRessource.getVisibles();

    const CartePiochable* carteDor = (indexColonne < visiblesDor.size()) ? visiblesDor[indexColonne] : nullptr;
    const CartePiochable* carteRes = (indexColonne < visiblesRes.size()) ? visiblesRes[indexColonne] : nullptr;

    if (carteDor != nullptr) {
        const int ptsDor = carteDor->getRecto().getValeurPoints();

        // 1 - Tybor possède les ressources demandées par la carte Dorure -> il marque ses points
        if (possedeRessourcesPour(carteDor->getRecto())) {
            piocheDorure.piocher(static_cast<int>(indexColonne));
            if (ptsDor > 0) {
                ajouterPoints(static_cast<unsigned int>(ptsDor));
            }
            return;
        }

        // 2 - La carte Dorure rapporte 5 points ou correspond à un objectif commun -> il la prend face verso
        if (ptsDor == 5 || correspondAUnObjectifCommun(*carteDor)) {
            const CartePiochable* prise = piocheDorure.piocher(static_cast<int>(indexColonne));
            cartesCollectees.push_back(prise);
            if (prise->getRegne() != Resource::AUCUNE) {
                compteurRegnes[prise->getRegne()]++;
            }
            return;
        }
    }

    // 3 - Sinon, il prend la carte Ressource de la colonne face verso
    if (carteRes != nullptr) {
        const CartePiochable* prise = piocheRessource.piocher(static_cast<int>(indexColonne));
        cartesCollectees.push_back(prise);
        if (prise->getRegne() != Resource::AUCUNE) {
            compteurRegnes[prise->getRegne()]++;
        }
    }
}

// Un tour de Tybor traite les deux premières colonnes de cartes visibles.
void Tybor::jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) {
    resoudreColonne(0, piocheRessource, piocheDorure);
    resoudreColonne(1, piocheRessource, piocheDorure);
}

// Pas de manuscrit, donc pas d'évaluation d'objectifs : son score est simplement ses points accumulés.
int Tybor::calculerScoreFinal() const {

    return static_cast<int>(score);
}
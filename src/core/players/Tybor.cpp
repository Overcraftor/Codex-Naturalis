#include "Tybor.h"
#include "Regnes.h"
#include "engine/Pioche.h"
#include "cards/Carte.h"
#include "cards/Face.h"
#include "scoring/Objectif.h"

Tybor::Tybor(const bool modeDifficile) : Participant("Tybor") {
    // Tybor commence avec une carte ressource de chaque règne, face verso (règle du mode solo)
    for (const InfoRegne& info : getRegnes())
        compteurRegnes[info.regne] = 1;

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
            dernierTour += "  Il a joue une dorure et marque " + std::to_string(ptsDor) + (ptsDor > 1 ? " points.\n" : " point.\n");
            return;
        }

        // 2 - La carte Dorure rapporte 5 points ou correspond à un objectif commun -> il la prend face verso
        if (ptsDor == 5 || correspondAUnObjectifCommun(*carteDor)) {
            const CartePiochable* prise = piocheDorure.piocher(static_cast<int>(indexColonne));
            cartesCollectees.push_back(prise);
            if (prise->getRegne() != Resource::AUCUNE) {
                compteurRegnes[prise->getRegne()]++;
                dernierTour += "  Il a pris une dorure " + getInfoRegne(prise->getRegne()).abreviation
                               + " et l'a posee face cachee.\n";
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
            dernierTour += "  Il a pris une carte ressource " + getInfoRegne(prise->getRegne()).abreviation
                           + " et l'a posee face cachee.\n";
        }
    }
}

// Un tour de Tybor traite les deux premières colonnes de cartes visibles.
void Tybor::jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) {
    dernierTour.clear();
    resoudreColonne(0, piocheRessource, piocheDorure);
    resoudreColonne(1, piocheRessource, piocheDorure);
    if (dernierTour.empty())
        dernierTour = "  Il n'a rien pu prendre.\n";

    dernierTour += "  Il a maintenant " + std::to_string(score) + (score > 1 ? " points." : " point.") + " Ses ressources :";
    for (size_t i = 0; i < getRegnes().size(); ++i)
        dernierTour += (i == 0 ? " " : " | ") + getRegnes()[i].abreviation + " "
                       + std::to_string(getNbCartesRegne(getRegnes()[i].regne));
    dernierTour += "\n";
}

// Pas de manuscrit, donc pas d'évaluation d'objectifs : son score est simplement ses points accumulés.
int Tybor::calculerScoreFinal() const {

    return static_cast<int>(score);
}

// Les 4 points d'avance du mode difficile sont déjà compris dans le score sauvegardé.
void Tybor::restaurer(const unsigned int nouveauScore,
                      const std::vector<const Objectif*>& nouveauxObjectifs,
                      const std::vector<const CartePiochable*>& cartes) {
    Participant::restaurer(nouveauScore, nouveauxObjectifs, cartes);
    cartesCollectees = cartes;

    // Le compteur se recalcule : 1 carte de chaque règne au départ, puis 1 par carte collectée
    for (const InfoRegne& info : getRegnes())
        compteurRegnes[info.regne] = 1;
    for (const CartePiochable* carte : cartesCollectees)
        compteurRegnes[carte->getRegne()]++;
}

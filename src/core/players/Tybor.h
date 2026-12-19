#pragma once

#include "Participant.h"
#include "Types.h"
#include <map>
#include <vector>

class CartePiochable;
class Pioche;
class Objectif;
class Face;

// Adversaire automatique du mode solo : il n'a ni manuscrit ni main, il collecte des cartes et marque des points.
class Tybor : public Participant {
private:
    // Cartes collectees par Tybor
    // (pointeurs non possédés, libérés par Partie via GameFactory::liberer)
    std::vector<const CartePiochable*> cartesCollectees;
    std::map<Resource, int> compteurRegnes;
    std::string dernierTour;   // description du dernier tour, remplie par jouerTour

    bool possedeRessourcesPour(const Face& recto) const;
    bool correspondAUnObjectifCommun(const CartePiochable& carte) const;
    void resoudreColonne(size_t indexColonne, Pioche& piocheRessource, Pioche& piocheDorure);

public:
    explicit Tybor(bool modeDifficile = false);
    ~Tybor() override = default;

    // Getters 
    const std::vector<const CartePiochable*>& getCartesCollectees() const { return cartesCollectees; }
    int getNbCartesRegne(Resource regne) const;

    void jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) override;
    int calculerScoreFinal() const override;
    std::string decrireDernierTour() const override { return dernierTour; }

    // Sauvegarde / chargement
    std::vector<const CartePiochable*> getCartes() const override { return cartesCollectees; }
    void restaurer(unsigned int nouveauScore,
                   const std::vector<const Objectif*>& nouveauxObjectifs,
                   const std::vector<const CartePiochable*>& cartes) override;
};
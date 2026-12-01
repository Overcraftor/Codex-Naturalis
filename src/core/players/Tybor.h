#pragma once

#include "Participant.h"
#include "Types.h"
#include <map>
#include <vector>

class CartePiochable;
class Pioche;
class Objectif;
class Face;

class Tybor : public Participant {
private:
    // Cartes collectees par Tybor
    std::vector<const CartePiochable*> cartesCollectees;
    std::map<Resource, int> compteurRegnes;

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
};
#pragma once

#include "Participant.h"
#include "Types.h"
#include <map>
#include <vector>

class CartePiochable;
class Pioche;
class Objectif;

class Tybor : public Participant {
private:
    // Cartes collectees par Tybor
    std::vector<const CartePiochable*> cartesCollectees;
    std::map<Resource, int> compteurRegnes;

    int choisirIndexCarteVisible(const std::vector<const CartePiochable*>& visibles) const;

public:
    Tybor();
    ~Tybor() = default;

    // Getters 
    const std::vector<const CartePiochable*>& getCartesCollectees() const { return cartesCollectees; }
    int getNbCartesRegne(Resource regne) const;

    // Tour de jeu de Tybor : retire 1 carte et marque ses points 
    void jouerTour(Pioche& piocheRessource, Pioche& piocheDorure);

    // Évalue les 2 objectifs de Tybor en fin de partie
    int calculerScoreFinal() const;
};
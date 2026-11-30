#pragma once

#include "Participant.h"
#include "board/Manuscrit.h"
#include <vector>

class CartePiochable;
class CarteDepart;
class Pioche;

class Joueur : public Participant {
private:
    Manuscrit manuscrit;
    std::vector<const CartePiochable*> main;

public:
    explicit Joueur(const std::string& nom);
    ~Joueur() = default;

    // getters
    const Manuscrit& getManuscrit() const { return manuscrit; }
    Manuscrit& getManuscrit() { return manuscrit; }
    const std::vector<const CartePiochable*>& getMain() const { return main; }

    // Mise en place : pose la carte de départ en (0, 0)
    void placerCarteDepart(const CarteDepart& carteDepart, bool recto);

    // Actions d'un tour 
    void jouerCarte(size_t indexMain, bool recto, int x, int y);
    void piocherVisible(Pioche& pioche, int indexVisible);
    void piocherSommet(Pioche& pioche);

    void jouerTour(Pioche& piocheRessource, Pioche& piocheDorure);
    int calculerScoreFinal() const;

    // score final avec les objectifs communs
    int calculerScoreFinalAvecCommuns(const std::vector<const Objectif*>& objectifsCommuns) const;
};
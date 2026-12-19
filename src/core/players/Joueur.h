#pragma once

#include "Participant.h"
#include "board/Manuscrit.h"
#include <vector>

class CartePiochable;
class CarteDepart;
class Pioche;

// Joueur humain : possède son manuscrit et une main de 3 cartes au plus.
class Joueur : public Participant {
private:
    Manuscrit manuscrit;
    // pointeurs non possédés : Partie libère les cartes avec GameFactory::liberer, une seule fois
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

    void jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) override;
    int calculerScoreFinal() const override;

    // Sauvegarde / chargement (le manuscrit est restauré à part, en reposant les cartes)
    std::vector<const CartePiochable*> getCartes() const override { return main; }
    void restaurer(unsigned int nouveauScore,
                   const std::vector<const Objectif*>& nouveauxObjectifs,
                   const std::vector<const CartePiochable*>& cartes) override;

    // score final avec les objectifs communs
    int calculerScoreFinalAvecCommuns(const std::vector<const Objectif*>& objectifsCommuns) const;
};
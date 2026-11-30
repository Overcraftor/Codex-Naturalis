#include <iostream>

#include "Affichage.h"
#include "board/Manuscrit.h"
#include "cards/Carte.h"
#include "engine/GameFactory.h"
#include "engine/Pioche.h"

int main()
{
    const auto cartesRessources = GameFactory::genererCartesRessources();
    const auto cartesDorures = GameFactory::genererCartesDorures();
    const auto cartesDepart = GameFactory::genererCartesDepart();

    PiocheRessource piocheRessources(cartesRessources);
    PiocheDorure piocheDorures(cartesDorures);

    // un petit manuscrit pour la demonstration
    Manuscrit manuscrit;
    manuscrit.poser(*cartesDepart.at(0), true, 0, 0);
    for (const CartePiochable* carte : cartesRessources) {
        const int x = manuscrit.getGrille().size() % 2 == 1 ? 1 : -1;
        if (manuscrit.peutPoser(*carte, true, x, 1))
            manuscrit.poser(*carte, true, x, 1);
    }

    std::cout << "Manuscrit\n";
    Affichage::afficherManuscrit(std::cout, manuscrit);
    Affichage::afficherInventaire(std::cout, manuscrit);
    std::cout << "\nPioches\n";
    Affichage::afficherPioches(std::cout, piocheRessources, piocheDorures);
    std::cout << "\nMain\n";
    Affichage::afficherMain(std::cout, {cartesRessources.at(0), cartesDorures.at(0)});
    Affichage::afficherLegende(std::cout);
    GameFactory::liberer(cartesRessources);
    GameFactory::liberer(cartesDorures);
    GameFactory::liberer(cartesDepart);
}

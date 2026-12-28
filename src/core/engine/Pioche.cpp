#include "Pioche.h"
#include <algorithm>
#include <random>
#include <stdexcept>

Pioche::Pioche(std::vector<const CartePiochable*> cartesInitiales) : reserve(std::move(cartesInitiales))
{
    // mélange du packet
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(reserve.begin(), reserve.end(), g);

    remplirMarche();
}

void Pioche::remplirMarche() {
    while (visibles.size() < 2 && !reserve.empty()) {
        visibles.push_back(reserve.back());
        reserve.pop_back();
    }
}

const CartePiochable* Pioche::piocher(const int index) {
    if (index < 0 || static_cast<size_t>(index) >= visibles.size())
        throw std::out_of_range("Index de carte visible invalide.");

    const CartePiochable* carteChoisie = visibles[index];

    if (!reserve.empty()) {
        visibles[index] = reserve.back();
        reserve.pop_back();
    } else {
        visibles.erase(visibles.begin() + index);
    }

    return carteChoisie;
}

const CartePiochable* Pioche::piocherSommet()
{
    if (reserve.empty())
        return nullptr;
    const CartePiochable* carte = reserve.back();
    reserve.pop_back();
    return carte;
}

bool Pioche::estVide() const {
    return reserve.empty() && visibles.empty();
}

const CartePiochable* Pioche::getSommet() const
{
    if (reserve.empty())
        return nullptr;

    return reserve.back();
}

int Pioche::getNbReserve() const {
    return  static_cast<int>(reserve.size());
}

const std::vector<const CartePiochable*>& Pioche::getVisibles() const {
    return visibles;
}

void Pioche::restaurer(const std::vector<const CartePiochable*>& nouvelleReserve,
                       const std::vector<const CartePiochable*>& nouvellesVisibles) {
    reserve = nouvelleReserve;
    visibles = nouvellesVisibles;
}

PiocheRessource::PiocheRessource(std::vector<const CartePiochable*> cartesInitiales)
    : Pioche(std::move(cartesInitiales))
{
}

PiocheDorure::PiocheDorure(std::vector<const CartePiochable*> cartesInitiales)
    : Pioche(std::move(cartesInitiales))
{
}
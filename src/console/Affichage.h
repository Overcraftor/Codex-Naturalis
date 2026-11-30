#pragma once

#include <iosfwd>
#include <vector>

class Carte;
class CartePiochable;
class Manuscrit;
class Pioche;

namespace Affichage {

void afficherCarte(std::ostream& out, const Carte& carte, bool recto);

void afficherMain(std::ostream& out, const std::vector<const CartePiochable*>& main);

void afficherPioches(std::ostream& out, const Pioche& ressources, const Pioche& dorures);

void afficherManuscrit(std::ostream& out, const Manuscrit& manuscrit);

void afficherInventaire(std::ostream& out, const Manuscrit& manuscrit);

void afficherLegende(std::ostream& out);

}
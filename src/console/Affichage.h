#pragma once

#include <iosfwd>
#include <vector>

class Carte;
class CartePiochable;
class Manuscrit;
class Objectif;
class Pioche;

// Rendu texte (console) des cartes, pioches, manuscrit et objectifs ; ne modifie jamais l'état du jeu.
namespace Affichage {

void afficherCarte(std::ostream& out, const Carte& carte, bool recto);

void afficherMain(std::ostream& out, const std::vector<const CartePiochable*>& main);

void afficherPioches(std::ostream& out, const Pioche& ressources, const Pioche& dorures);

void afficherManuscrit(std::ostream& out, const Manuscrit& manuscrit);

void afficherInventaire(std::ostream& out, const Manuscrit& manuscrit);

void afficherObjectif(std::ostream& out, const Objectif& objectif);

// Explication complète des symboles (début de partie).
void afficherLegende(std::ostream& out);

// Rappel des symboles en une ligne (à chaque tour).
void afficherRappel(std::ostream& out);

}
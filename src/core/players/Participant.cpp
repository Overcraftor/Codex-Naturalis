#include "Participant.h"
#include <stdexcept>

Participant::Participant(const std::string& nom) : nom(nom), score(0) {
    if (nom.empty()) {
        throw std::invalid_argument("Le nom d'un participant ne peut pas être vide.");
    }
}

void Participant::ajouterPoints(const unsigned int points) {
    score += points;
}

// on garde juste le pointeur, c'est Partie qui libère l'objectif
void Participant::ajouterObjectif(const Objectif* obj) {
    if (!obj) {
        throw std::invalid_argument("Objectif nul invalide.");
    }
    objectifs.push_back(obj);
}

// les cartes sont gérées dans Joueur et Tybor
void Participant::restaurer(const unsigned int nouveauScore,
                            const std::vector<const Objectif*>& nouveauxObjectifs,
                            const std::vector<const CartePiochable*>& /*cartes*/) {
    score = nouveauScore;
    objectifs = nouveauxObjectifs;
}

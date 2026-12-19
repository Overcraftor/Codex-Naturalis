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

// On stocke seulement le pointeur : l'objectif reste la propriété de Partie.
void Participant::ajouterObjectif(const Objectif* obj) {
    if (!obj) {
        throw std::invalid_argument("Objectif nul invalide.");
    }
    objectifs.push_back(obj);
}

// Les cartes sont ignorées ici : seules les classes filles savent où les ranger.
void Participant::restaurer(const unsigned int nouveauScore,
                            const std::vector<const Objectif*>& nouveauxObjectifs,
                            const std::vector<const CartePiochable*>& /*cartes*/) {
    score = nouveauScore;
    objectifs = nouveauxObjectifs;
}

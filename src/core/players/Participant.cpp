#include "Participant.h"
#include <stdexcept>

Participant::Participant(const std::string& nom) : nom(nom), score(0) {
    if (nom.empty()) {
        throw std::invalid_argument("Le nom d'un participant ne peut pas être vide.");
    }
}

void Participant::ajouterPoints(int points) {
    if (points < 0) {
        throw std::invalid_argument("Impossible d'ajouter un nombre négatif de points.");
    }
    score += points;
}

void Participant::ajouterObjectif(const Objectif* obj) {
    if (!obj) {
        throw std::invalid_argument("Objectif nul invalide.");
    }
    objectifs.push_back(obj);
}
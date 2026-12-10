#pragma once

#include <string>
#include <vector>
#include "Types.h"

// Toutes les informations sur un règne, rassemblées à un seul endroit.
// Pour ajouter un règne (par exemple un règne aquatique dans une extension) :
// ajouter la valeur dans l'enum Resource (Types.h) et une ligne dans Regnes.cpp.
struct InfoRegne {
    Resource regne;
    std::string cleJson;      // écriture dans les fichiers assets/*.json, ex. "VEGETAL"
    std::string nom;          // ex. "végétal"
    std::string abreviation;  // ex. "VEG" (console et cartes Qt)
    std::string couleur;      // couleur de la carte dans Qt, ex. "#a8e6cf"
};

// Les règnes du jeu, dans l'ordre d'affichage
const std::vector<InfoRegne>& getRegnes();

// Informations d'un règne ; lève std::invalid_argument pour Resource::AUCUNE
const InfoRegne& getInfoRegne(Resource regne);

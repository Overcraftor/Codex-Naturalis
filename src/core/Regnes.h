#pragma once

#include <string>
#include <vector>
#include "Types.h"

// Toutes les informations sur un règne (et plus bas sur un objet), rassemblées à un seul endroit.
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

// Même principe pour les objets (plume, encrier, parchemin)
struct InfoObjet {
    Object objet;
    std::string cleJson;      // ex. "PLUME"
    std::string nom;          // ex. "plume"
    std::string abreviation;  // ex. "PLU"
};

const std::vector<InfoObjet>& getObjets();

// lève std::invalid_argument pour Object::AUCUN
const InfoObjet& getInfoObjet(Object objet);

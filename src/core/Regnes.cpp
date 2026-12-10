#include "Regnes.h"
#include <stdexcept>

const std::vector<InfoRegne>& getRegnes() {
    static const std::vector<InfoRegne> regnes = {
        {Resource::VEGETAL,    "VEGETAL",    "végétal",    "VEG", "#a8e6cf"},
        {Resource::ANIMAL,     "ANIMAL",     "animal",     "ANI", "#a8d8ea"},
        {Resource::CHAMPIGNON, "CHAMPIGNON", "champignon", "CHA", "#ffaaa5"},
        {Resource::INSECTE,    "INSECTE",    "insecte",    "INS", "#d4a5ff"},
    };
    return regnes;
}

const InfoRegne& getInfoRegne(const Resource regne) {
    for (const InfoRegne& info : getRegnes())
        if (info.regne == regne)
            return info;
    throw std::invalid_argument("Règne inconnu.");
}

const std::vector<InfoObjet>& getObjets() {
    static const std::vector<InfoObjet> objets = {
        {Object::PLUME,     "PLUME",     "plume",     "PLU"},
        {Object::ENCRIER,   "ENCRIER",   "encrier",   "ENC"},
        {Object::PARCHEMIN, "PARCHEMIN", "parchemin", "PAR"},
    };
    return objets;
}

const InfoObjet& getInfoObjet(const Object objet) {
    for (const InfoObjet& info : getObjets())
        if (info.objet == objet)
            return info;
    throw std::invalid_argument("Objet inconnu.");
}

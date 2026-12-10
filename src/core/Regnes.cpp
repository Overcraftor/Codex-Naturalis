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

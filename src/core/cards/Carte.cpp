#include "Carte.h"

#include <utility>

Carte::Carte(int id, Face* recto, Face* verso)
    : id(id), recto(recto), verso(verso)
{
}

const Face& Carte::getRecto() const {
    return *recto;
}

const Face& Carte::getVerso() const
{
    return *verso;
}

CartePiochable::CartePiochable(int id, Face* recto, Face* verso, const Resource r)
    : Carte(id, recto, verso), regne(r)
{
}

Resource CartePiochable::getRegne() const {
    return regne;
}

CarteRessource::CarteRessource(int id, Face* recto, Face* verso, const Resource r)
    : CartePiochable(id, recto, verso, r)
{
}

CarteDorure::CarteDorure(int id, Face* recto, Face* verso, const Resource r)
    : CartePiochable(id, recto, verso, r)
{
}
CarteDepart::CarteDepart(int id, Face* recto, Face* verso)
    : Carte(id, recto, verso)
{
}

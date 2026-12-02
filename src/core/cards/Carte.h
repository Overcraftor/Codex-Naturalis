#pragma once

#include "Face.h"

class Carte {
    int id;
    Face* recto;
    Face* verso;

protected:
    Carte(int id, Face* recto, Face* verso);

public:
    virtual ~Carte()
    {
        delete recto;
        delete verso;
    };

    Carte(const Carte&) = delete;
    Carte& operator=(const Carte&) = delete;

    // getters
    int getId() const { return id; }
    const Face& getRecto() const;
    const Face& getVerso() const;
};


class CartePiochable : public Carte {
    Resource regne;

protected:
    CartePiochable(int id, Face* recto, Face* verso, Resource r);

public:
    ~CartePiochable() = default;

    // getters
    Resource getRegne() const;
};


class CarteRessource : public CartePiochable {
public:
    CarteRessource(int id, Face* recto, Face* verso, Resource r);
    ~CarteRessource() = default;
};


class CarteDorure : public CartePiochable {
public:
    CarteDorure(int id, Face* recto, Face* verso, Resource r);
    ~CarteDorure() = default;
};

class CarteDepart : public Carte {
public:
    CarteDepart(int id, Face* recto, Face* verso);
    ~CarteDepart() = default;
};
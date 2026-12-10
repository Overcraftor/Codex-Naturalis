#pragma once

#include <string>
#include "Face.h"

class Carte {
    int id;
    Face* recto;
    Face* verso;

protected:
    Carte(int id, Face* recto, Face* verso);

public:
    virtual ~Carte(){
        delete recto;
        delete verso;
    };

    Carte(const Carte&) = delete;
    Carte& operator=(const Carte&) = delete;

    // getters
    int getId() const { return id; }
    const Face& getRecto() const;
    const Face& getVerso() const;

    // Chaque type de carte se décrit lui-même : pas besoin de tester son type avec dynamic_cast
    virtual std::string getType() const = 0;                     // "Ressource", "Dorure", "Depart"
    virtual Resource getRegne() const { return Resource::AUCUNE; } // la carte de départ n'a pas de règne
};


class CartePiochable : public Carte {
    Resource regne;

protected:
    CartePiochable(int id, Face* recto, Face* verso, Resource r);

public:
    ~CartePiochable() override = default;

    Resource getRegne() const override;
};


class CarteRessource : public CartePiochable {
public:
    CarteRessource(int id, Face* recto, Face* verso, Resource r);
    ~CarteRessource() override = default;

    std::string getType() const override { return "Ressource"; }
};


class CarteDorure : public CartePiochable {
public:
    CarteDorure(int id, Face* recto, Face* verso, Resource r);
    ~CarteDorure() override = default;

    std::string getType() const override { return "Dorure"; }
};

class CarteDepart : public Carte {
public:
    CarteDepart(int id, Face* recto, Face* verso);
    ~CarteDepart() override = default;

    std::string getType() const override { return "Depart"; }
};
#pragma once

#include <map>
#include <utility>
#include <vector>
#include "Types.h"

class Manuscrit;
class CartePiochable;

class Objectif {
protected:
    int points;

public:
    explicit Objectif(const int pts) : points(pts) {}
    virtual ~Objectif() = default;

    // nombre de points gagnes a la fin de la partie
    virtual int evaluer(const Manuscrit& m) const = 0;
    virtual bool correspondATybor(const CartePiochable& carte) const = 0;

    int getPoints() const { return points; }
};


class ObjectifRessources : public Objectif {
    Resource ressource;
    int quantite;

public:
    ObjectifRessources(const int pts, const Resource r, const int qte = 3)
        : Objectif(pts), ressource(r), quantite(qte) {}

    int evaluer(const Manuscrit& m) const override;
    bool correspondATybor(const CartePiochable& carte) const override;
    Resource getRessource() const { return ressource; }
    int getQuantite() const { return quantite; }
};

class ObjectifObjets : public Objectif {
    std::vector<Object> objets;

public:
    ObjectifObjets(const int pts, std::vector<Object> objs)
        : Objectif(pts), objets(std::move(objs)) {}

    int evaluer(const Manuscrit& m) const override;
    bool correspondATybor(const CartePiochable& carte) const override;
        const std::vector<Object>& getObjets() const { return objets; }
};


class ObjectifMotif : public Objectif {
    std::vector<std::pair<int, int>> offsets;
    std::vector<Resource> regnesCibles;

public:
    ObjectifMotif(int pts, std::vector<std::pair<int, int>> positionsRelatives, std::vector<Resource> regne);

    int evaluer(const Manuscrit& m) const override;
    bool correspondATybor(const CartePiochable& carte) const override;
        const std::vector<std::pair<int, int>>& getPositions() const { return offsets; }
    const std::vector<Resource>& getRegnes() const { return regnesCibles; }
};
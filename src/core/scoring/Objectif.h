#pragma once

#include <map>
#include <ostream>
#include <string>
#include <utility>
#include <vector>
#include "Types.h"

class Manuscrit;
class CartePiochable;

class Objectif {
protected:
    int id;
    int points;

public:
    explicit Objectif(const int id, const int pts) : id(id), points(pts) {}
    virtual ~Objectif() = default;

    // nombre de points gagnes a la fin de la partie
    virtual int evaluer(const Manuscrit& m) const = 0;
    virtual bool favorise(const CartePiochable& carte) const = 0;

    // Description de la condition, sans les points (ex. "par lot de 3 VEG").
    // Chaque type d'objectif la redéfinit : les interfaces n'ont pas à connaître les types.
    virtual std::string toString() const = 0;

    // Template Method : la partie commune (les points) est écrite ici, la partie qui change vient de toString()
    void afficher(std::ostream& f) const;

    int getPoints() const { return points; }
    int getId() const { return id; }
};


class ObjectifRessources : public Objectif {
    Resource ressource;
    int quantite;

public:
    ObjectifRessources(const int id, const int pts, const Resource r, const int qte = 3)
        : Objectif(id, pts), ressource(r), quantite(qte) {}

    int evaluer(const Manuscrit& m) const override;
    bool favorise(const CartePiochable& carte) const override;
    std::string toString() const override;
    Resource getRessource() const { return ressource; }
    int getQuantite() const { return quantite; }
};

class ObjectifObjets : public Objectif {
    std::vector<Object> objets;

public:
    ObjectifObjets(const int id, const int pts, std::vector<Object> objs)
        : Objectif(id, pts), objets(std::move(objs)) {}

    int evaluer(const Manuscrit& m) const override;
    bool favorise(const CartePiochable& carte) const override;
    std::string toString() const override;
    const std::vector<Object>& getObjets() const { return objets; }
};


class ObjectifMotif : public Objectif {
    std::vector<std::pair<int, int>> offsets;
    std::vector<Resource> regnesCibles;

public:
    ObjectifMotif(const int id, const int pts, std::vector<std::pair<int, int>> positionsRelatives, std::vector<Resource> regne);

    int evaluer(const Manuscrit& m) const override;
    bool favorise(const CartePiochable& carte) const override;
    std::string toString() const override;   // le motif dessiné sur plusieurs lignes

    const std::vector<std::pair<int, int>>& getPositions() const { return offsets; }
    const std::vector<Resource>& getRegnes() const { return regnesCibles; }
};
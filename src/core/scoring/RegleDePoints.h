#pragma once
#include "Types.h"

class Manuscrit;
struct Placement;

// Règle de points d'une carte dorure, appliquée une seule fois, au moment où la carte est posée (recto).
class RegleDePoints {
protected:
    int valeur;

public:
    explicit RegleDePoints(const int val) : valeur(val) {}
    virtual ~RegleDePoints() = default;

    RegleDePoints(const RegleDePoints&) = delete;
    RegleDePoints& operator=(const RegleDePoints&) = delete;

    virtual int calculer(const Manuscrit& m, const Placement& p) const = 0; // doit être rédéfinie

    int getValeur() const { return valeur; }
};


class PointsFixes : public RegleDePoints {
public:
    explicit PointsFixes(const int val) : RegleDePoints(val) {}

    int calculer(const Manuscrit& m, const Placement& p) const override;
};

class PointsParObjet : public RegleDePoints {
    Object objetCible;

public:
    PointsParObjet(const int val, const Object obj) : RegleDePoints(val), objetCible(obj) {}
    int calculer(const Manuscrit& m, const Placement& p) const override;
};

// Points pour chaque coin de cartes déjà posées que cette carte vient recouvrir.
class PointsParCoinRecouvert : public RegleDePoints {
public:
    explicit PointsParCoinRecouvert(const int val) : RegleDePoints(val) {}
    int calculer(const Manuscrit& m, const Placement& p) const override;
};
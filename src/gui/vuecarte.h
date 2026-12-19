#ifndef VUECARTE_H
#define VUECARTE_H

#include <QPushButton>
#include "cards/Carte.h"
#include <array>

class VueCarte : public QPushButton
{
    Q_OBJECT
public:
    explicit VueCarte(const Carte* c = nullptr, bool recto = true, QWidget* parent = nullptr);

    const Carte* getCarte() const {return carte; }
    bool isRecto() const { return estRecto; }

    void setCarte(const Carte* c, bool recto = true);
    void setFaceRecto(bool recto);
    void setSelected(bool selected);
    void rafraichirAffichage();
    void setCoinsRecouverts(const std::array<bool, 4>& recouverts);
signals:
    void carteClicked(VueCarte* vc);
private:
    const Carte* carte;
    bool estRecto = true;
    bool estSelectionnee = false;
    std::array<bool, 4> coinsRecouverts = {false, false, false, false};

};

#endif // VUECARTE_H
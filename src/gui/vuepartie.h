#pragma once

#ifndef VUEPARTIE_H
#define VUEPARTIE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <vector>

#include "vuecarte.h"
#include "engine/GameFactory.h"
#include "engine/Pioche.h"
#include "board/Manuscrit.h"

class VuePartie : public QWidget {
    Q_OBJECT
public:
    explicit VuePartie(QWidget* parent = nullptr);

private:

    std::vector<const CartePiochable*> poolRessources;
    std::vector<const CartePiochable*> poolDorures;
    PiocheRessource* piocheRessource = nullptr;
    PiocheDorure* piocheDorure = nullptr;
    Manuscrit manuscrit;

    int indexCarteSelectionnee = 0;

    QLabel* lblInfo;
    QLabel* lblRessources;
    QScrollArea* zonePlateau;
    QWidget* conteneurGrille;
    QGridLayout* layoutGrille;

    std::vector<VueCarte*> cartesMain; // Les 3 cartes de la main du joueur
    QPushButton* btnRetourner;
    QPushButton* btnQuitter;

    void selectionnerCarteMain(int index);
    void mettreAJourCompteurs();

private slots:
    void gererClicCarteMain(VueCarte* vc);
};

#endif // VUEPARTIE_H
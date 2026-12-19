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
#include "engine/Partie.h"
#include "vuescores.h"
#include "vueobjectifs.h"

class VuePartie : public QWidget {
    Q_OBJECT
public:
    explicit VuePartie(Partie& partie, QWidget* parent = nullptr);

private:
    Partie& partie;

    VueScores* vueScores;
    VueObjectifs* vueObjectifs;

    int indexCarteSelectionnee = 0;

    QLabel* lblInfo;
    QLabel* lblRessources;
    QScrollArea* zonePlateau;
    QWidget* conteneurGrille;
    QGridLayout* layoutGrille;

    std::vector<VueCarte*> cartesMain;
    QPushButton* btnRetourner;
    QPushButton* btnQuitter;

    QHBoxLayout* layoutMain;
    VueCarte* sommetRessource;
    VueCarte* sommetDorure;
    VueCarte* visiblesRessource[2];
    VueCarte* visiblesDorure[2];

    QLabel* lblTybor;

    void selectionnerCarteMain(int index);
    void mettreAJourCompteurs();
    void rafraichirPlateau();

    void rafraichirMain();
    void rafraichirPioches();
    void rafraichirTout();

    void executerMiseEnPlace();
    void afficherTourTybor(int scoreAvant);

private slots:
    void gererClicCarteMain(VueCarte* vc);
    void gererClicCasePlateau(int x, int y);
    void gererPiocheVisible(TypePioche type, int index);
    void gererPiocheSommet(TypePioche type);
signals:
    void retourAccueil();
};

#endif // VUEPARTIE_H
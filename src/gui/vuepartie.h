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
#include <QStackedWidget>
#include <vector>

#include "vuecarte.h"
#include "engine/Partie.h"
#include "vuescores.h"
#include "vueobjectifs.h"

// Fenêtre principale du jeu : affiche le plateau, la main, les pioches, les scores et les objectifs du joueur pendant son tour
class VuePartie : public QWidget {
    Q_OBJECT
public:
    explicit VuePartie(Partie& partie, QWidget* parent = nullptr);

private:
    Partie& partie;

    //colonne sur le côté droit
    VueScores* vueScores;
    VueObjectifs* vueObjectifs;
    QLabel* lblTybor; //seulement si mode solo

    int indexCarteSelectionnee = 0;

    //partie haute et plateau de jeu
    QLabel* lblInfo;
    QLabel* lblRessources;
    QScrollArea* zonePlateau;
    QWidget* conteneurGrille;
    QGridLayout* layoutGrille;

    //main du joueur et boutons pour retourner et quitter
    QHBoxLayout* layoutMain;
    std::vector<VueCarte*> cartesMain;
    QPushButton* btnRetourner;
    QPushButton* btnQuitter;

    //pioches Ressource et Dorure (avec sommet caché et 2 cartes visibles)
    VueCarte* sommetRessource;
    VueCarte* sommetDorure;
    VueCarte* visiblesRessource[2];
    VueCarte* visiblesDorure[2];



    //mise à jour de l'affichage
    void selectionnerCarteMain(int index);
    void mettreAJourCompteurs();
    void rafraichirPlateau();
    void rafraichirMain();
    void rafraichirPioches();
    void rafraichirTout();

    //mise en place
    void executerMiseEnPlace();

    //mise à jour de l'encart de Tybor après son tour
    void afficherTourTybor(int scoreAvant);
    int scoreTybor() const;

    //après une pose ou une pioche : sauvegarde, tour de Tybor, passage au joueur suivant, fin de partie
    void apresAction(int joueurAvant, int scoreTyborAvant);

    //page de jeu (0) et page de passage entre deux joueurs (1)
    QStackedWidget* pages;
    QLabel* lblPassage;
    QPushButton* btnJoueurSuivant;

private slots:
    void gererClicCarteMain(VueCarte* vc);
    void gererClicCasePlateau(int x, int y);
    void gererPiocheVisible(TypePioche type, int index);
    void gererPiocheSommet(TypePioche type);
signals:
    //quand le joueur veut revenir à l'écran d'accueil
    void retourAccueil();
};

#endif // VUEPARTIE_H
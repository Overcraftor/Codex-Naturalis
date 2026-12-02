#pragma once
 
#include <string>
#include <vector>
#include "Types.h"
#include "engine/Pioche.h"
#include "scoring/ScoreFinal.h"
 
class Joueur;
class Tybor;
class CarteDepart;
class CartePiochable;
class Objectif;
 
// Étape dans laquelle se trouve la partie
enum class Phase { MISE_EN_PLACE, POSE, PIOCHE, TERMINEE };
 
// Pioche visée par une action de pioche
enum class TypePioche { RESSOURCE, DORURE };
 
class Partie {
    // ----- Cartes et objectifs : créés par GameFactory, la partie en est propriétaire -----
    // (déclarés AVANT les pioches : l'ordre de déclaration compte, voir le constructeur)
    std::vector<const CartePiochable*> cartesRessources;
    std::vector<const CartePiochable*> cartesDorures;
    std::vector<const CarteDepart*> cartesDepart;
    std::vector<const Objectif*> objectifs;
 
    PiocheRessource piocheRessource;
    PiocheDorure piocheDorure;
 
    // ----- Participants -----
    GameMode mode;
    std::vector<Joueur*> joueurs;   // créés avec new, détruits dans ~Partie
    Tybor* tybor;                   // nullptr en multijoueur
 
    std::vector<const Objectif*> objectifsCommuns; 
 
    // ----- Avancement -----
    Phase phase;
    int joueurCourant;
    bool finDeclenchee;         // 20 points atteints ou pioches vides
    int toursDeTableRestants;
 
    // ----- Résultats (remplis à la fin) -----
    std::vector<ScoreFinal> scoresFinaux;   // même index que "joueurs"
 
    // ----- Outils internes -----
    void verifierPhase(Phase attendue) const;
    void verifierIndexJoueur(int indexJoueur) const;
    Pioche& getPioche(TypePioche type);
    void finirTour();
    void verifierDeclenchementFin();
    void passerAuJoueurSuivant();
    void calculerResultats();
    void libererTout();
 
public:
    // 1 nom = mode solo contre Tybor, 2 à 4 noms = multijoueur
    explicit Partie(const std::vector<std::string>& nomsJoueurs, bool tyborDifficile = false);
    ~Partie();
 
    // Une partie possède des pointeurs : on interdit la copie
    Partie(const Partie&) = delete;
    Partie& operator=(const Partie&) = delete;
 
    // ----- Mise en place (phase MISE_EN_PLACE) -----
    const CarteDepart& getCarteDepart(int indexJoueur) const;
    const Objectif& getObjectifPropose(int indexJoueur, int choix) const;  // choix : 0 ou 1
    void choisirFaceDepart(int indexJoueur, bool recto);
    void choisirObjectifSecret(int indexJoueur, int choix);
    void commencer();
 
    // ----- Actions du joueur courant -----
    void poser(int indexMain, bool recto, int x, int y);    // phase POSE
    void piocherVisible(TypePioche type, int index);        // phase PIOCHE
    void piocherSommet(TypePioche type);                    // phase PIOCHE
 
    // ----- Consultation (pour l'affichage) -----
    Phase getPhase() const { return phase; }
    GameMode getMode() const { return mode; }
    bool isFinDeclenchee() const { return finDeclenchee; }
    int getNbJoueurs() const;
    const Joueur& getJoueur(int indexJoueur) const;
    int getIndexJoueurCourant() const { return joueurCourant; }
    const Joueur& getJoueurCourant() const;
    const Tybor* getTybor() const { return tybor; }
    const Pioche& getPiocheRessource() const { return piocheRessource; }
    const Pioche& getPiocheDorure() const { return piocheDorure; }
    const std::vector<const Objectif*>& getObjectifsCommuns() const { return objectifsCommuns; }
 
    // ----- Résultats (phase TERMINEE) -----
    const std::vector<ScoreFinal>& getScoresFinaux() const;
    std::vector<int> getClassement() const;   // index des joueurs, du 1er au dernier
    std::vector<int> getGagnants() const;     // plusieurs index en cas d'égalité parfaite
};
 
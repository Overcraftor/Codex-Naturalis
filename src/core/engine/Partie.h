#pragma once
 
#include <string>
#include <nlohmann/json_fwd.hpp>
#include <vector>
#include "Types.h"
#include "engine/Pioche.h"
#include "scoring/ScoreFinal.h"
 
class Joueur;
class Participant;
class CarteDepart;
class CartePiochable;
class Objectif;
 
// Étape dans laquelle se trouve la partie
enum class Phase { MISE_EN_PLACE, POSE, PIOCHE, TERMINEE };
 
// Pioche visée par une action de pioche
enum class TypePioche { RESSOURCE, DORURE };
 
class Partie {
    // ----- Cartes et objectifs -----
    std::vector<const CartePiochable*> cartesRessources;
    std::vector<const CartePiochable*> cartesDorures;
    std::vector<const CarteDepart*> cartesDepart;
    std::vector<const Objectif*> objectifs;
 
    PiocheRessource piocheRessource;
    PiocheDorure piocheDorure;
 
    // ----- Participants -----
    GameMode mode;
    std::vector<Joueur*> joueurs;   // joueurs humains, créés avec new, détruits dans ~Partie
    // Adversaires automatiques (Tybor en solo, vide en multijoueur), créés avec new, détruits dans ~Partie.
    // Partie ne connaît que Participant : une nouvelle IA est une nouvelle classe fille de Participant.
    std::vector<Participant*> adversaires;
 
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
    void restaurer(const nlohmann::json& j);   // utilisée par charger()
 
public:
    // 1 nom + un adversaire automatique = mode solo, 2 à 4 noms sans adversaire = multijoueur.
    // L'adversaire est créé par l'interface (ex. new Tybor(difficile)) ; Partie le détruit.
    explicit Partie(const std::vector<std::string>& nomsJoueurs, Participant* adversaire = nullptr);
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
    int getNbAdversaires() const { return static_cast<int>(adversaires.size()); }
    const Participant& getAdversaire(int index) const;
    const Pioche& getPiocheRessource() const { return piocheRessource; }
    const Pioche& getPiocheDorure() const { return piocheDorure; }
    const std::vector<const Objectif*>& getObjectifsCommuns() const { return objectifsCommuns; }
 
    // ----- Résultats (phase TERMINEE) -----
    const std::vector<ScoreFinal>& getScoresFinaux() const;
    std::vector<int> getClassement() const;   // index des joueurs, du 1er au dernier
    std::vector<int> getGagnants() const;     // plusieurs index en cas d'égalité parfaite
    // Mode solo : l'adversaire qui a le plus de points, et si le joueur l'a battu (une égalité est une défaite)
    const Participant& getMeilleurAdversaire() const;
    bool isAdversaireBattu() const;

    // ----- Sauvegarde / chargement -----
    // Écrit toute la partie dans un fichier JSON (possible dans n'importe quelle phase)
    void sauvegarder(const std::string& fichier) const;
    static bool sauvegardeExiste(const std::string& fichier);
    // Vrai si la sauvegarde est une partie solo : il faut alors donner un adversaire à charger()
    static bool sauvegardeEnSolo(const std::string& fichier);
    // Recrée la partie sauvegardée ; l'appelant doit détruire la Partie renvoyée (delete).
    // L'adversaire est pris en charge comme dans le constructeur : détruit par Partie, ou ici en cas d'erreur.
    // Lève std::runtime_error si le fichier est absent ou invalide.
    static Partie* charger(const std::string& fichier, Participant* adversaire = nullptr);
    static void supprimerSauvegarde(const std::string& fichier);
};

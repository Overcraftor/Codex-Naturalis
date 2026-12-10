#include "engine/Partie.h"
#include "engine/GameFactory.h"
#include "players/Joueur.h"
#include "cards/Carte.h"
#include "scoring/Objectif.h"
#include <algorithm> // std::shuffle
#include <random>    // std::random_device, std::mt19937
#include <stdexcept> // les exceptions

// ===== Construction / destruction =====

Partie::Partie(const std::vector<std::string>& nomsJoueurs, Participant* adversaire)
    : cartesRessources(GameFactory::genererCartesRessources()),
      cartesDorures(GameFactory::genererCartesDorures()),
      cartesDepart(GameFactory::genererCartesDepart()),
      objectifs(GameFactory::genererObjectifs()),
      piocheRessource(cartesRessources),
      piocheDorure(cartesDorures),
      mode(adversaire != nullptr ? GameMode::SOLO : GameMode::MULTIPLAYER),
      phase(Phase::MISE_EN_PLACE),
      joueurCourant(0),
      finDeclenchee(false),
      toursDeTableRestants(0)
{
    // On garde l'adversaire tout de suite : libererTout() le détruira si une exception est levée
    if (adversaire != nullptr) {
        adversaires.push_back(adversaire);
    }

    if (nomsJoueurs.empty() || nomsJoueurs.size() > 4) {
        libererTout(); // le destructeur ne sera pas appelé si le constructeur lève une exception
        throw std::invalid_argument("Il faut entre 1 et 4 joueurs.");
    }
    if ((nomsJoueurs.size() == 1) != (adversaire != nullptr)) {
        libererTout();
        throw std::invalid_argument("Un adversaire automatique en solo (1 joueur), aucun en multijoueur.");
    }

    std::random_device rd; // mélanger les cartes de départ et les objectifs
    std::mt19937 g(rd());
    std::shuffle(cartesDepart.begin(), cartesDepart.end(), g);
    std::shuffle(objectifs.begin(), objectifs.end(), g);

    objectifsCommuns.push_back(objectifs[0]);
    objectifsCommuns.push_back(objectifs[1]);

    // Les adversaires automatiques visent les objectifs communs
    for (auto& ia : adversaires) {
        ia->ajouterObjectif(objectifsCommuns[0]);
        ia->ajouterObjectif(objectifsCommuns[1]);
    }

    for (const auto& nom : nomsJoueurs) {
        if (nom.empty()) {
            libererTout();
            throw std::invalid_argument("Nom de joueur vide.");
        }
        joueurs.push_back(new Joueur(nom));
        joueurs.back()->piocherSommet(piocheRessource);
        joueurs.back()->piocherSommet(piocheRessource);
        joueurs.back()->piocherSommet(piocheDorure);
    }
}

Partie::~Partie() {
    libererTout();
}

void Partie::libererTout() {
    for (auto& joueur : joueurs) {
        delete joueur;
    }
    joueurs.clear();
    for (auto& ia : adversaires) {
        delete ia;
    }
    adversaires.clear();

    GameFactory::liberer(cartesRessources);
    GameFactory::liberer(cartesDorures);
    GameFactory::liberer(cartesDepart);
    GameFactory::liberer(objectifs);

    cartesRessources.clear();
    cartesDorures.clear();
    cartesDepart.clear();
    objectifs.clear();
}

// ===== Outils internes =====

void Partie::verifierPhase(Phase attendue) const {
    if (phase != attendue) {
        throw std::logic_error("Phase incorrecte pour cette action.");
    }
}

void Partie::verifierIndexJoueur(int indexJoueur) const {
    if (indexJoueur < 0 || indexJoueur >= getNbJoueurs()) {
        throw std::out_of_range("Index de joueur invalide.");
    }
}

Pioche& Partie::getPioche(TypePioche type) {
    if (type == TypePioche::RESSOURCE) return piocheRessource;
    else return piocheDorure;
}

// ===== Mise en place =====

const CarteDepart& Partie::getCarteDepart(int indexJoueur) const {
    verifierIndexJoueur(indexJoueur);
    return *cartesDepart[indexJoueur];
}

const Objectif& Partie::getObjectifPropose(int indexJoueur, int choix) const {
    verifierIndexJoueur(indexJoueur);
    if (choix != 0 && choix != 1) {
        throw std::out_of_range("Le choix d'objectif doit valoir 0 ou 1.");
    }
    // Les deux premiers objectifs sont les communs, puis 2 objectifs par joueur
    return *objectifs[2 + 2 * indexJoueur + choix];
}

void Partie::choisirFaceDepart(int indexJoueur, bool recto) {
    verifierPhase(Phase::MISE_EN_PLACE);
    verifierIndexJoueur(indexJoueur);
    if (!joueurs[indexJoueur]->getManuscrit().getGrille().empty()) {
        throw std::logic_error("Le joueur a déjà posé sa carte de départ.");
    }
    joueurs[indexJoueur]->placerCarteDepart(*cartesDepart[indexJoueur], recto);
}

void Partie::choisirObjectifSecret(int indexJoueur, int choix) {
    verifierPhase(Phase::MISE_EN_PLACE);
    verifierIndexJoueur(indexJoueur);
    if (!joueurs[indexJoueur]->getObjectifs().empty()) {
        throw std::logic_error("Le joueur a déjà choisi son objectif secret.");
    }
    // ajouterObjectif attend un pointeur : & donne l'adresse de l'objectif
    joueurs[indexJoueur]->ajouterObjectif(&getObjectifPropose(indexJoueur, choix));
}

void Partie::commencer() {
    verifierPhase(Phase::MISE_EN_PLACE);
    for (const auto& joueur : joueurs) {
        if (joueur->getManuscrit().getGrille().empty()) {
            throw std::logic_error("Tous les joueurs doivent poser leur carte de départ.");
        }
        if (joueur->getObjectifs().empty()) {
            throw std::logic_error("Tous les joueurs doivent choisir leur objectif secret.");
        }
    }
    joueurCourant = 0;
    phase = Phase::POSE;
}

// ===== Actions du joueur courant =====

void Partie::poser(int indexMain, bool recto, int x, int y) {
    verifierPhase(Phase::POSE);
    joueurs[joueurCourant]->jouerCarte(indexMain, recto, x, y); // lève une exception si la pose est invalide
    // Plus aucune carte nulle part (réserves et cartes visibles) : rien à piocher
    if (piocheRessource.estVide() && piocheDorure.estVide()) {
        finirTour();
    } else {
        phase = Phase::PIOCHE;
    }
}

void Partie::piocherVisible(TypePioche type, int index) {
    verifierPhase(Phase::PIOCHE);
    joueurs[joueurCourant]->piocherVisible(getPioche(type), index);
    finirTour();
}

void Partie::piocherSommet(TypePioche type) {
    verifierPhase(Phase::PIOCHE);
    // On teste la réserve : si elle est vide, Pioche::piocherSommet renvoie nullptr sans prévenir
    if (getPioche(type).getNbReserve() == 0) {
        throw std::logic_error("La pioche est vide.");
    }
    joueurs[joueurCourant]->piocherSommet(getPioche(type));
    finirTour();
}

// ===== Fin de tour et fin de partie =====

void Partie::finirTour() {
    for (auto& ia : adversaires)
        ia->jouerTour(piocheRessource, piocheDorure);
    verifierDeclenchementFin();
    passerAuJoueurSuivant();
}

void Partie::verifierDeclenchementFin() {
    if (finDeclenchee) return;
    bool vingtPoints = false;
    for (const auto& joueur : joueurs)
        if (joueur->getScore() >= 20) vingtPoints = true;
    for (const auto& ia : adversaires)
        if (ia->getScore() >= 20) vingtPoints = true;
    bool piochesVides = piocheRessource.getNbReserve() == 0 && piocheDorure.getNbReserve() == 0;
    if (vingtPoints || piochesVides) {
        finDeclenchee = true;
        toursDeTableRestants = 1; // le tour de table supplémentaire
    }
}

void Partie::passerAuJoueurSuivant() {
    joueurCourant++;
    if (joueurCourant >= getNbJoueurs()) { // fin d'un tour de table
        joueurCourant = 0;                 // avant le test, pour rester valide
        if (finDeclenchee) {               // on ne décompte qu'en fin de partie
            if (toursDeTableRestants == 0) {
                phase = Phase::TERMINEE;
                calculerResultats();
                return;
            }
            toursDeTableRestants--;
        }
    }
    phase = Phase::POSE;
}

void Partie::calculerResultats() {
    scoresFinaux.clear();
    for (int i = 0; i < getNbJoueurs(); i++) {
        const Joueur* joueur = joueurs[i];

        // L'objectif secret est le seul objectif que possède un joueur
        const Objectif* secret = joueur->getObjectifs()[0];

        ScoreFinal score = calculerScoreFinal(
            static_cast<int>(joueur->getScore()), // points marqués en posant
            joueur->getManuscrit(),               // pour évaluer les objectifs
            objectifsCommuns,                     // les 2 objectifs communs
            secret);                              // son objectif secret

        scoresFinaux.push_back(score); // scoresFinaux[i] = score du joueur i
    }
}

// ===== Consultation =====

int Partie::getNbJoueurs() const {
    return static_cast<int>(joueurs.size());
}

const Joueur& Partie::getJoueur(int indexJoueur) const {
    verifierIndexJoueur(indexJoueur);
    return *joueurs[indexJoueur];
}

const Joueur& Partie::getJoueurCourant() const {
    return getJoueur(joueurCourant);
}

const Participant& Partie::getAdversaire(int index) const {
    if (index < 0 || index >= getNbAdversaires()) {
        throw std::out_of_range("Index d'adversaire invalide.");
    }
    return *adversaires[index];
}


// ===== Résultats (phase TERMINEE uniquement) =====

const std::vector<ScoreFinal>& Partie::getScoresFinaux() const {
    verifierPhase(Phase::TERMINEE);
    return scoresFinaux;
}

// Index des joueurs du premier au dernier (total, puis points d'objectifs).
std::vector<int> Partie::getClassement() const {
    verifierPhase(Phase::TERMINEE);
    std::vector<int> classement(getNbJoueurs());
    bool dejaClasse[4] = { false, false, false, false }; // max 4 joueurs
    for (int i = 0; i < getNbJoueurs(); i++) {
        int meilleurIndex = -1;
        for (int j = 0; j < getNbJoueurs(); j++) {
            if (!dejaClasse[j]) {
                if (meilleurIndex == -1 || scoresFinaux[j].total() > scoresFinaux[meilleurIndex].total() ||
                    (scoresFinaux[j].total() == scoresFinaux[meilleurIndex].total() &&
                     scoresFinaux[j].pointsObjectifs > scoresFinaux[meilleurIndex].pointsObjectifs)) {
                    meilleurIndex = j;
                }
            }
        }
        classement[i] = meilleurIndex;
        dejaClasse[meilleurIndex] = true;
    }
    return classement;
}

// Index du ou des gagnants (plusieurs seulement en cas d'égalité parfaite).
std::vector<int> Partie::getGagnants() const {
    verifierPhase(Phase::TERMINEE);
    std::vector<int> gagnants;
    for (const auto index : determinerGagnants(scoresFinaux)) {
        gagnants.push_back(static_cast<int>(index));
    }
    return gagnants;
}

// ===== Mode solo =====

const Participant& Partie::getMeilleurAdversaire() const {
    verifierPhase(Phase::TERMINEE);
    if (adversaires.empty()) {
        throw std::logic_error("Pas d'adversaire automatique dans cette partie.");
    }
    const Participant* meilleur = adversaires[0];
    for (const auto& ia : adversaires)
        if (ia->calculerScoreFinal() > meilleur->calculerScoreFinal())
            meilleur = ia;
    return *meilleur;
}

bool Partie::isAdversaireBattu() const {
    return scoresFinaux[0].total() > getMeilleurAdversaire().calculerScoreFinal();
}

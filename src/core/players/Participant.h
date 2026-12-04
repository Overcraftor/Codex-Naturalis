#pragma once

#include <string> 
#include <vector>

class Objectif;
class Pioche;

// Base commune à Joueur et Tybor : nom, score de partie et objectifs.
class Participant {
    std::string nom;

protected:
    explicit Participant(const std::string& nom);
    unsigned int score;
    // pointeurs non possédés : les objectifs appartiennent à Partie (libérés par GameFactory::liberer, une seule fois)
    std::vector<const Objectif*> objectifs;

public:
    virtual ~Participant() = default;

    // getters
    const std::string& getNom() const { return nom; }
    unsigned int getScore() const { return score; }
    const std::vector<const Objectif*>& getObjectifs() const { return objectifs; }

    // setters
    void ajouterPoints(unsigned int points);
    void ajouterObjectif(const Objectif* obj);

    virtual void jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) = 0;

    virtual int calculerScoreFinal() const = 0;
};



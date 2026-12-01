#pragma once

#include <string> 
#include <vector>

class Objectif;
class Pioche;

class Participant {
    std::string nom;

protected:
    explicit Participant(const std::string& nom) : nom(nom), score(0) {}
    int score;
    std::vector<const Objectif*> objectifs;

public:
    virtual ~Participant() = default;

    // getters
    const std::string& getNom() const { return nom; }
    int getScore() const { return score; }
    const std::vector<const Objectif*>& getObjectifs() const { return objectifs; }

    // setters
    void ajouterPoints(int points) { score += points; }
    void ajouterObjectif(const Objectif* obj) { objectifs.push_back(obj); }

    virtual void jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) = 0;

    virtual int calculerScoreFinal() const = 0;
};



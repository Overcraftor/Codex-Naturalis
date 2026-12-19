#pragma once

#include <string> 
#include <vector>

class Objectif;
class Pioche;
class CartePiochable;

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

    // classe de base polymorphe manipulée par pointeur : pas de copie
    Participant(const Participant&) = delete;
    Participant& operator=(const Participant&) = delete;

    // getters
    const std::string& getNom() const { return nom; }
    unsigned int getScore() const { return score; }
    const std::vector<const Objectif*>& getObjectifs() const { return objectifs; }

    // setters
    void ajouterPoints(unsigned int points);
    void ajouterObjectif(const Objectif* obj);

    virtual void jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) = 0;

    virtual int calculerScoreFinal() const = 0;

    // Ce qu'a fait le participant à son dernier tour, pour l'afficher sans connaître sa classe.
    // Vide par défaut (un joueur humain voit lui-même ce qu'il fait).
    virtual std::string decrireDernierTour() const { return ""; }

    // ----- Sauvegarde / chargement -----
    // Cartes que le participant a devant lui : la main d'un joueur, les cartes collectées par Tybor.
    // Vide par défaut : une IA qui garde des cartes redéfinit getCartes et restaurer.
    virtual std::vector<const CartePiochable*> getCartes() const { return {}; }
    // Remplace l'état du participant par celui de la sauvegarde
    virtual void restaurer(unsigned int nouveauScore,
                           const std::vector<const Objectif*>& nouveauxObjectifs,
                           const std::vector<const CartePiochable*>& cartes);
};



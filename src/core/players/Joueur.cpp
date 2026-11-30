#include "Joueur.h"
#include "cards/Carte.h"
#include "cards/Face.h"
#include "engine/Pioche.h"
#include "scoring/Objectif.h"
#include <stdexcept>

Joueur::Joueur(const std::string& nom) : Participant(nom) {}

void Joueur::placerCarteDepart(const CarteDepart& carteDepart, bool recto) {
    manuscrit.poser(carteDepart, recto, 0, 0);
}

void Joueur::jouerCarte(size_t indexMain, bool recto, int x, int y) {
    if (indexMain >= main.size()) {
        throw std::out_of_range("Index de carte en main invalide.");
    }

    const CartePiochable* carte = main[indexMain];
    if (carte == nullptr) {
        throw std::invalid_argument("Carte en main nulle.");
    }

    if (!manuscrit.peutPoser(*carte, recto, x, y)) {
        throw std::invalid_argument("Placement invalide sur le manuscrit.");
    }

    // Pose de la carte sur le manuscrit (maj ressources/objets et recouvrements)
    manuscrit.poser(*carte, recto, x, y);

    // Calcul des points gagnés par cette pose
    if (recto) {
        std::optional<Placement> placementOpt = manuscrit.getPlacement(x, y);
        if (placementOpt.has_value()) {
            int pointsGagnes = carte->getRecto().getPoints(manuscrit, placementOpt.value());
            if (pointsGagnes > 0) {
                ajouterPoints(pointsGagnes);
            }
        }
    }

    // Retrait de la carte de la main du joueur
    main.erase(main.begin() + static_cast<long>(indexMain));
}

void Joueur::piocherVisible(Pioche& pioche, int indexVisible) {
    if (main.size() >= 3) {
        throw std::logic_error("La main du joueur contient déjà 3 cartes.");
    }

    const CartePiochable* cartePiochee = pioche.piocher(indexVisible);
    if (cartePiochee != nullptr) {
        main.push_back(cartePiochee);
    }
}

void Joueur::piocherSommet(Pioche& pioche) {
    if (main.size() >= 3) {
        throw std::logic_error("La main du joueur contient déjà 3 cartes.");
    }

    const CartePiochable* cartePiochee = pioche.piocherSommet();
    if (cartePiochee != nullptr) {
        main.push_back(cartePiochee);
    }
}

void Joueur::jouerTour(Pioche& piocheRessource, Pioche& piocheDorure) {
}

int Joueur::calculerScoreFinal() const {
    int total = score;

    for (size_t i = 0; i < objectifs.size(); ++i) {
        const Objectif* obj = objectifs[i];
        if (obj != nullptr) {
            total += obj->evaluer(manuscrit);
        }
    }

    return total;
}

int Joueur::calculerScoreFinalAvecCommuns(const std::vector<const Objectif*>& objectifsCommuns) const {
    int total = calculerScoreFinal();

    for (size_t i = 0; i < objectifsCommuns.size(); ++i) {
        const Objectif* obj = objectifsCommuns[i];
        if (obj != nullptr) {
            total += obj->evaluer(manuscrit);
        }
    }

    return total;
}
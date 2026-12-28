#ifndef VUEFINPARTIE_H
#define VUEFINPARTIE_H

#include <QDialog>

class Partie;

// Écran de fin : détail des points de chaque joueur, classement et gagnant.
// En solo, compare le score du joueur à celui des adversaires automatiques (Tybor).
class VueFinPartie : public QDialog {
    Q_OBJECT
public:
    // La partie doit être dans la phase TERMINEE
    explicit VueFinPartie(const Partie& partie, QWidget* parent = nullptr);

    // Vrai si le joueur a cliqué sur « Nouvelle partie »
    bool isNouvellePartie() const { return nouvellePartie; }

private:
    bool nouvellePartie = false;
};

#endif // VUEFINPARTIE_H

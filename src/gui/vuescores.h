#ifndef VUESCORES_H
#define VUESCORES_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>

class Partie;

// Tableau des scores pendant la partie : un joueur par ligne,
// le joueur courant est mis en avant. En solo, les adversaires (Tybor) sont ajoutés à la fin.
class VueScores : public QWidget {
    Q_OBJECT
public:
    explicit VueScores(QWidget* parent = nullptr);

    // À appeler après chaque action (pose, pioche)
    void mettreAJour(const Partie& partie);

private:
    QVBoxLayout* layoutLignes;

    QVBoxLayout* layoutPrincipal;
    QLabel* lblPioches;

    void viderLignes();
    void ajouterLigne(const QString& couleur, const QString& nom, unsigned int score, bool courant);
};

#endif // VUESCORES_H

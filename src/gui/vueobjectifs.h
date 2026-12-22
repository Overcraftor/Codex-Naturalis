#ifndef VUEOBJECTIFS_H
#define VUEOBJECTIFS_H

#include <QWidget>
#include <QVBoxLayout>

class Partie;
class Objectif;

// Affiche les 2 objectifs communs et l'objectif secret du joueur courant.
class VueObjectifs : public QWidget {
    Q_OBJECT
public:
    explicit VueObjectifs(QWidget* parent = nullptr);

    // À appeler à chaque changement de joueur
    void mettreAJour(const Partie& partie);

    // Petit cadre qui décrit un objectif (réutilisé par l'écran de fin)
    static QWidget* creerVueObjectif(const Objectif& objectif, QWidget* parent);

private:
    QVBoxLayout* layoutCommuns;
    QVBoxLayout* layoutSecret;
    class QLabel* lblSecret;

    static void vider(QVBoxLayout* layout);
};

#endif // VUEOBJECTIFS_H

#ifndef VUEPARAMETRES_H
#define VUEPARAMETRES_H

#include <QDialog>
#include <QButtonGroup>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <string>
#include <vector>

// Fenêtre affichée au lancement : nouvelle partie ou reprise,
// nombre de joueurs, noms, et difficulté de Tybor en solo.
class VueParametres : public QDialog {
    Q_OBJECT
public:
    // repriseDisponible : vrai s'il existe une partie sauvegardée
    explicit VueParametres(bool repriseDisponible = false, QWidget* parent = nullptr);

    bool isReprise() const { return reprise; }
    int getNbJoueurs() const { return groupeNbJoueurs->checkedId(); }
    std::vector<std::string> getNoms() const;   // 1 nom = solo contre Tybor
    bool isTyborDifficile() const;

    void setNbJoueurs(int nb);

private:
    bool reprise = false;

    QButtonGroup* groupeNbJoueurs;    // id du bouton = nombre de joueurs
    QWidget* lignesNoms[4];
    QLineEdit* editNoms[4];
    QWidget* zoneDifficulte;
    QButtonGroup* groupeDifficulte;   // 0 = normal, 1 = difficile
    QPushButton* btnNouvelle;
    QPushButton* btnReprendre;
    QPushButton* btnQuitter;

    QPushButton* creerBoutonChoix(const QString& texte);

private slots:
    void mettreAJourChamps(int nbJoueurs);
    void lancerNouvellePartie();
    void reprendrePartie();
};

#endif // VUEPARAMETRES_H

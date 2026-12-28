#include "vuescores.h"

#include <QLabel>
#include <QHBoxLayout>
#include "engine/Partie.h"
#include "players/Joueur.h"
#include "players/Participant.h"

// Mêmes couleurs que dans la fenêtre de paramétrage
static const char* couleursJoueurs[4] = {"#c0392b", "#2e6fb5", "#3f8f4a", "#d4a017"};

VueScores::VueScores(QWidget* parent) : QWidget(parent) {
    setObjectName("vueScores");
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet("QWidget#vueScores { background: white; border: 1px solid #cccccc; border-radius: 4px; }"
                  "QLabel { color: #1f3a5f; font-size: 14px; border: none; background: transparent; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    QLabel* titre = new QLabel("Scores", this);
    titre->setStyleSheet("font-weight: bold; font-size: 15px;");
    layout->addWidget(titre);

    layoutLignes = new QVBoxLayout();
    layout->addLayout(layoutLignes);

    lblPioches = new QLabel(this);
    layout->addWidget(lblPioches);

    layout->addStretch();


}

void VueScores::viderLignes() {
    while (QLayoutItem* item = layoutLignes->takeAt(0)) {
        delete item->widget();
        delete item;
    }
}

void VueScores::ajouterLigne(const QString& couleur, const QString& nom, unsigned int score, bool courant) {
    QWidget* ligne = new QWidget(this);
    ligne->setObjectName("ligne");
    ligne->setAttribute(Qt::WA_StyledBackground, true);
    QString fond = "transparent";
    if (courant) {
        fond = "#dce8f5";
    }
    ligne->setStyleSheet("QWidget#ligne { background: " + fond + "; border-radius: 3px; }");

    QHBoxLayout* layout = new QHBoxLayout(ligne);
    layout->setContentsMargins(6, 4, 6, 4);

    QLabel* pastille = new QLabel(ligne);
    pastille->setFixedSize(12, 12);
    pastille->setStyleSheet(QString("background-color: %1; border-radius: 6px;").arg(couleur));

    QLabel* lblNom = new QLabel(nom, ligne);
    if (courant)
        lblNom->setStyleSheet("font-weight: bold;");
    QString unite = " pt";
    if (score > 1) {
        unite = " pts";
    }
    QLabel* lblScore = new QLabel(QString::number(score) + unite, ligne);
    lblScore->setStyleSheet("font-weight: bold;");

    layout->addWidget(pastille);
    layout->addWidget(lblNom);
    layout->addStretch();
    layout->addWidget(lblScore);
    layoutLignes->addWidget(ligne);
}

void VueScores::mettreAJour(const Partie& partie) {
    viderLignes();
    for (int i = 0; i < partie.getNbJoueurs(); ++i) {
        const Joueur& joueur = partie.getJoueur(i);
        const bool courant = (i == partie.getIndexJoueurCourant() && partie.getPhase() != Phase::TERMINEE);
        ajouterLigne(couleursJoueurs[i], QString::fromStdString(joueur.getNom()), joueur.getScore(), courant);
    }
    for (int i = 0; i < partie.getNbAdversaires(); ++i) {
        const Participant& ia = partie.getAdversaire(i);
        ajouterLigne("#7f7f7f", QString::fromStdString(ia.getNom()), ia.getScore(), false);
    }

    int nbRes = partie.getPiocheRessource().getNbReserve();
    int nbDor = partie.getPiocheDorure().getNbReserve();
    lblPioches->setText(QString("Nombre de cartes restantes :\nRessources : %1 \nDorures : %2").arg(nbRes).arg(nbDor));

}

#include "vuefinpartie.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include "engine/Partie.h"
#include "players/Joueur.h"
#include "players/Participant.h"
#include "scoring/ScoreFinal.h"

//feuille de style Qt de la fenêtre
static const char* styleFenetre = R"(
    QDialog { background-color: white; }
    QLabel { color: #1f3a5f; font-size: 14px; }
    QLabel#titre { font-size: 26px; font-weight: bold; }
    QLabel#resultat { font-size: 17px; font-weight: bold; color: #1f4e79; }
    QTableWidget { background: white; border: 1px solid #cccccc; font-size: 14px; color: #1f3a5f; gridline-color: #e5e5e5; }
    QHeaderView::section { background: #1f4e79; color: white; padding: 5px; border: none; font-weight: bold; }
    QPushButton { font-size: 14px; border-radius: 3px; padding: 6px 12px; }
    QPushButton#principal { background: #1f4e79; color: white; border: none; }
    QPushButton#principal:hover { background: #2c6399; }
    QPushButton#secondaire { background: white; border: 1px solid #b8b8b8; color: #1f3a5f; }
)";

VueFinPartie::VueFinPartie(const Partie& partie, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Codex Naturalis - Fin de partie");
    setStyleSheet(styleFenetre);
    setMinimumWidth(520);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(12);

    QLabel* titre = new QLabel("Fin de partie", this);
    titre->setObjectName("titre");
    titre->setAlignment(Qt::AlignCenter);
    layout->addWidget(titre);

    const std::vector<ScoreFinal>& scores = partie.getScoresFinaux();
    const std::vector<int> classement = partie.getClassement();
    const bool solo = (partie.getNbAdversaires() > 0);

    //tableau des scores: rang, nom, points de partie, points d'objectifs, total
    const int nbLignes = static_cast<int>(classement.size()) + partie.getNbAdversaires();
    QTableWidget* tableau = new QTableWidget(nbLignes, 5, this);
    tableau->setHorizontalHeaderLabels({"Rang", "Joueur", "Partie", "Objectifs", "Total"});
    tableau->verticalHeader()->hide();
    tableau->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableau->setSelectionMode(QAbstractItemView::NoSelection);
    tableau->setFocusPolicy(Qt::NoFocus);
    tableau->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableau->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    //crée une cellule centrée, en gras si besoin
    auto cellule = [](const QString& texte, bool gras = false) {
        QTableWidgetItem* item = new QTableWidgetItem(texte);
        item->setTextAlignment(Qt::AlignCenter);
        if (gras) {
            QFont f = item->font();
            f.setBold(true);
            item->setFont(f);
        }
        return item;
    };

    //remplissage des lignes pour les joueurs (pas Tybor) dans l'ordre du classement
    int ligne = 0;
    for (size_t rang = 0; rang < classement.size(); ++rang) {
        const int index = classement[rang];
        const ScoreFinal& score = scores[static_cast<size_t>(index)];
        QString texteRang = "";
        if (!solo) {
            texteRang = QString::number(rang + 1);
        }
        tableau->setItem(ligne, 0, cellule(texteRang));
        tableau->setItem(ligne, 1, cellule(QString::fromStdString(partie.getJoueur(index).getNom()), rang == 0));
        tableau->setItem(ligne, 2, cellule(QString::number(score.pointsPartie)));
        tableau->setItem(ligne, 3, cellule(QString::number(score.pointsObjectifs)));
        tableau->setItem(ligne, 4, cellule(QString::number(score.total()), true));
        ++ligne;
    }
    // Adversaires automatiques (Tybor) : pas de points d'objectifs séparés
    for (int i = 0; i < partie.getNbAdversaires(); ++i) {
        const Participant& ia = partie.getAdversaire(i);
        tableau->setItem(ligne, 0, cellule(""));
        tableau->setItem(ligne, 1, cellule(QString::fromStdString(ia.getNom())));
        tableau->setItem(ligne, 2, cellule(QString::number(ia.getScore())));
        tableau->setItem(ligne, 3, cellule("-"));
        tableau->setItem(ligne, 4, cellule(QString::number(ia.calculerScoreFinal()), true));
        ++ligne;
    }
    if (solo)
        tableau->hideColumn(0);   // pas de rang en solo
    //ajuste la hauteur du tableau au nombre de lignes
    tableau->resizeRowsToContents();
    int hauteur = tableau->horizontalHeader()->height() + 6;
    for (int i = 0; i < nbLignes; ++i)
        hauteur += tableau->rowHeight(i);
    tableau->setFixedHeight(hauteur);
    layout->addWidget(tableau);

    //Phrase de résultat (même logique que la console)
    QString resultat;
    if (solo) {
        // le gagnant du mode solo est calculé par Partie
        const QString nomIa = QString::fromStdString(partie.getMeilleurAdversaire().getNom());
        if (partie.isAdversaireBattu())
            resultat = "Bravo " + QString::fromStdString(partie.getJoueur(0).getNom()) + ", vous avez battu " + nomIa + " !";
        else
            resultat = nomIa + " remporte la partie.";
    } else {
        const std::vector<int> gagnants = partie.getGagnants();
        if (gagnants.size() == 1) {
            resultat = QString::fromStdString(partie.getJoueur(gagnants.front()).getNom()) + " remporte la partie !";
        } else {
            QStringList noms;
            for (int index : gagnants)
                noms << QString::fromStdString(partie.getJoueur(index).getNom());
            resultat = "Égalité entre " + noms.join(", ");
        }
    }
    QLabel* lblResultat = new QLabel(resultat, this);
    lblResultat->setObjectName("resultat");
    lblResultat->setAlignment(Qt::AlignCenter);
    layout->addWidget(lblResultat);

    //boutons Quitter et Nouvelle partie
    QPushButton* btnQuitter = new QPushButton("Quitter", this);
    btnQuitter->setObjectName("secondaire");
    QPushButton* btnNouvelle = new QPushButton("Nouvelle partie", this);
    btnNouvelle->setObjectName("principal");
    btnNouvelle->setDefault(true);

    QHBoxLayout* layoutBoutons = new QHBoxLayout();
    layoutBoutons->addWidget(btnQuitter);
    layoutBoutons->addStretch();
    layoutBoutons->addWidget(btnNouvelle);
    layout->addLayout(layoutBoutons);

    connect(btnQuitter, &QPushButton::clicked, this, &QDialog::reject);
    connect(btnNouvelle, &QPushButton::clicked, this, [this]() {
        nouvellePartie = true;
        accept();
    });
}

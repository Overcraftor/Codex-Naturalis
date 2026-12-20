#include "vueparametres.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

// Couleurs des pions des joueurs (rouge, bleu, vert, jaune)
static const char* couleursJoueurs[4] = {"#c0392b", "#2e6fb5", "#3f8f4a", "#d4a017"};

// Style de la fenêtre (fond blanc, boutons bleus)
static const char* styleFenetre = R"(
    QDialog { background-color: white; }
    QLabel { color: #1f3a5f; font-size: 14px; }
    QLabel#titre { font-size: 26px; font-weight: bold; }
    QLabel#section { font-weight: bold; }
    QFrame#cadre { background-color: white; border: 1px solid #cccccc; border-radius: 4px; }
    QLineEdit { background: white; color: #1f3a5f; border: 1px solid #b8b8b8; border-radius: 3px; padding: 5px; font-size: 14px; }
    QLineEdit:focus { border: 1px solid #1f4e79; }
    QPushButton { font-size: 14px; border-radius: 3px; padding: 6px 12px; }
    QPushButton#choix { background: white; border: 1px solid #b8b8b8; color: #1f3a5f; }
    QPushButton#choix:checked { background: #1f4e79; border: 1px solid #1f4e79; color: white; }
    QPushButton#principal { background: #1f4e79; color: white; border: none; }
    QPushButton#principal:hover { background: #2c6399; }
    QPushButton#secondaire { background: white; border: 1px solid #b8b8b8; color: #1f3a5f; }
    QPushButton#secondaire:disabled { color: #aaaaaa; }
)";

QPushButton* VueParametres::creerBoutonChoix(const QString& texte) {
    QPushButton* bouton = new QPushButton(texte, this);
    bouton->setObjectName("choix");
    bouton->setCheckable(true);
    bouton->setCursor(Qt::PointingHandCursor);
    return bouton;
}

VueParametres::VueParametres(bool repriseDisponible, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Codex Naturalis");
    setStyleSheet(styleFenetre);
    setMinimumWidth(420);

    QVBoxLayout* layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->setContentsMargins(20, 16, 20, 16);
    layoutPrincipal->setSpacing(14);

    QLabel* titre = new QLabel("Codex Naturalis", this);
    titre->setObjectName("titre");
    titre->setAlignment(Qt::AlignCenter);
    layoutPrincipal->addWidget(titre);

    QFrame* cadre = new QFrame(this);
    cadre->setObjectName("cadre");
    QVBoxLayout* layoutCadre = new QVBoxLayout(cadre);
    layoutCadre->setContentsMargins(20, 16, 20, 16);
    layoutCadre->setSpacing(10);

    QLabel* lblNb = new QLabel("Nombre de joueurs", cadre);
    lblNb->setObjectName("section");
    layoutCadre->addWidget(lblNb);

    QHBoxLayout* layoutNb = new QHBoxLayout();
    groupeNbJoueurs = new QButtonGroup(this);
    const QString textesNb[4] = {"Solo", "2", "3", "4"};
    for (int i = 0; i < 4; ++i) {
        QPushButton* bouton = creerBoutonChoix(textesNb[i]);
        groupeNbJoueurs->addButton(bouton, i + 1);
        layoutNb->addWidget(bouton);
    }
    layoutCadre->addLayout(layoutNb);

    QLabel* lblNoms = new QLabel("Joueurs", cadre);
    lblNoms->setObjectName("section");
    layoutCadre->addSpacing(6);
    layoutCadre->addWidget(lblNoms);

    // Une ligne par joueur : pastille de couleur + champ du nom
    for (int i = 0; i < 4; i++) {
        lignesNoms[i] = new QWidget(cadre);
        QHBoxLayout* ligne = new QHBoxLayout(lignesNoms[i]);
        ligne->setContentsMargins(0, 0, 0, 0);

        QLabel* pastille = new QLabel(lignesNoms[i]);
        pastille->setFixedSize(16, 16);
        pastille->setStyleSheet(QString("background-color: %1; border-radius: 8px;").arg(couleursJoueurs[i]));

        editNoms[i] = new QLineEdit(lignesNoms[i]);
        editNoms[i]->setPlaceholderText("Joueur " + QString::number(i + 1));
        editNoms[i]->setMaxLength(20);

        ligne->addWidget(pastille);
        ligne->addWidget(editNoms[i]);
        layoutCadre->addWidget(lignesNoms[i]);
    }

    // Difficulté de Tybor, visible seulement en solo
    zoneDifficulte = new QWidget(cadre);
    QVBoxLayout* layoutDiff = new QVBoxLayout(zoneDifficulte);
    layoutDiff->setContentsMargins(0, 6, 0, 0);
    QLabel* lblDiff = new QLabel("Difficulté de Tybor", zoneDifficulte);
    lblDiff->setObjectName("section");
    layoutDiff->addWidget(lblDiff);

    QHBoxLayout* layoutBoutonsDiff = new QHBoxLayout();
    groupeDifficulte = new QButtonGroup(this);
    QPushButton* btnNormal = creerBoutonChoix("Normal");
    QPushButton* btnDifficile = creerBoutonChoix("Difficile");
    groupeDifficulte->addButton(btnNormal, 0);
    groupeDifficulte->addButton(btnDifficile, 1);
    btnNormal->setChecked(true);
    layoutBoutonsDiff->addWidget(btnNormal);
    layoutBoutonsDiff->addWidget(btnDifficile);
    layoutDiff->addLayout(layoutBoutonsDiff);
    layoutCadre->addWidget(zoneDifficulte);

    layoutPrincipal->addWidget(cadre);

    btnNouvelle = new QPushButton("Nouvelle partie", this);
    btnNouvelle->setObjectName("principal");
    btnNouvelle->setDefault(true);
    btnNouvelle->setCursor(Qt::PointingHandCursor);

    btnReprendre = new QPushButton("Reprendre la partie", this);
    btnReprendre->setObjectName("secondaire");
    btnReprendre->setEnabled(repriseDisponible);
    if (!repriseDisponible)
        btnReprendre->setToolTip("Aucune partie sauvegardée");

    btnQuitter = new QPushButton("Quitter", this);
    btnQuitter->setObjectName("secondaire");

    QHBoxLayout* layoutBoutons = new QHBoxLayout();
    layoutBoutons->addWidget(btnQuitter);
    layoutBoutons->addStretch();
    layoutBoutons->addWidget(btnReprendre);
    layoutBoutons->addWidget(btnNouvelle);
    layoutPrincipal->addLayout(layoutBoutons);

    connect(groupeNbJoueurs, &QButtonGroup::idClicked, this, &VueParametres::mettreAJourChamps);
    connect(btnNouvelle, &QPushButton::clicked, this, &VueParametres::lancerNouvellePartie);
    connect(btnReprendre, &QPushButton::clicked, this, &VueParametres::reprendrePartie);
    connect(btnQuitter, &QPushButton::clicked, this, &QDialog::reject);

    setNbJoueurs(2);
    editNoms[0]->setFocus();
}

void VueParametres::setNbJoueurs(int nb) {
    groupeNbJoueurs->button(nb)->setChecked(true);
    mettreAJourChamps(nb);
}

// On n'affiche que les champs utiles : autant de noms que de joueurs,
// et la difficulté seulement en solo.
void VueParametres::mettreAJourChamps(int nbJoueurs) {
    for (int i = 0; i < 4; i++)
        lignesNoms[i]->setVisible(i < nbJoueurs);
    zoneDifficulte->setVisible(nbJoueurs == 1);
    adjustSize();
}

std::vector<std::string> VueParametres::getNoms() const {
    std::vector<std::string> noms;
    for (int i = 0; i < getNbJoueurs(); ++i) {
        QString nom = editNoms[i]->text().trimmed();
        if (nom.isEmpty())
            nom = "Joueur " + QString::number(i + 1);   // même nom par défaut que dans la console
        noms.push_back(nom.toStdString());
    }
    return noms;
}

bool VueParametres::isTyborDifficile() const {
    return getNbJoueurs() == 1 && groupeDifficulte->checkedId() == 1;
}

void VueParametres::lancerNouvellePartie() {
    reprise = false;
    accept();
}

void VueParametres::reprendrePartie() {
    reprise = true;
    accept();
}

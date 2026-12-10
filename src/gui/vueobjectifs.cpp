#include "vueobjectifs.h"

#include <QLabel>
#include <QGridLayout>
#include <algorithm>
#include "engine/Partie.h"
#include "players/Joueur.h"
#include "scoring/Objectif.h"

// Couleurs des règnes, les mêmes que dans VueCarte
static QString couleurRegne(Resource r) {
    switch (r) {
        case Resource::VEGETAL:    return "#a8e6cf";
        case Resource::ANIMAL:     return "#a8d8ea";
        case Resource::CHAMPIGNON: return "#ffaaa5";
        case Resource::INSECTE:    return "#d4a5ff";
        default:                   return "#dddddd";
    }
}

static QString nomRegne(Resource r) {
    switch (r) {
        case Resource::VEGETAL:    return "végétal";
        case Resource::ANIMAL:     return "animal";
        case Resource::CHAMPIGNON: return "champignon";
        case Resource::INSECTE:    return "insecte";
        default:                   return "?";
    }
}

static QString nomObjet(Object o) {
    switch (o) {
        case Object::PLUME:     return "plume";
        case Object::ENCRIER:   return "encrier";
        case Object::PARCHEMIN: return "parchemin";
        default:                return "?";
    }
}

VueObjectifs::VueObjectifs(QWidget* parent) : QWidget(parent) {
    setObjectName("vueObjectifs");
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet("QWidget#vueObjectifs { background: white; border: 1px solid #c9bb9b; border-radius: 4px; }"
                  "QLabel { color: #1f3a5f; font-size: 13px; border: none; background: transparent; }");

    QVBoxLayout* layout = new QVBoxLayout(this);

    QLabel* titreCommuns = new QLabel("Objectifs communs", this);
    titreCommuns->setStyleSheet("font-weight: bold; font-size: 15px;");
    layout->addWidget(titreCommuns);
    layoutCommuns = new QVBoxLayout();
    layout->addLayout(layoutCommuns);

    lblSecret = new QLabel("Objectif secret", this);
    lblSecret->setStyleSheet("font-weight: bold; font-size: 15px;");
    layout->addSpacing(8);
    layout->addWidget(lblSecret);
    layoutSecret = new QVBoxLayout();
    layout->addLayout(layoutSecret);
    layout->addStretch();
}

void VueObjectifs::vider(QVBoxLayout* layout) {
    while (QLayoutItem* item = layout->takeAt(0)) {
        delete item->widget();
        delete item;
    }
}

QWidget* VueObjectifs::creerVueObjectif(const Objectif& objectif, QWidget* parent) {
    QWidget* cadre = new QWidget(parent);
    cadre->setObjectName("objectif");
    cadre->setAttribute(Qt::WA_StyledBackground, true);
    cadre->setStyleSheet("QWidget#objectif { background: #f7f2e6; border: 1px solid #d9ccae; border-radius: 3px; }"
                         "QLabel { border: none; color: #1f3a5f; background: transparent; }");

    QHBoxLayout* layout = new QHBoxLayout(cadre);
    layout->setContentsMargins(8, 6, 8, 6);

    QLabel* points = new QLabel(QString::number(objectif.getPoints()) + " pts", cadre);
    points->setStyleSheet("font-weight: bold; font-size: 15px; color: #1f4e79;");
    points->setFixedWidth(48);
    layout->addWidget(points);

    if (const auto* ressources = dynamic_cast<const ObjectifRessources*>(&objectif)) {
        QLabel* texte = new QLabel(QString("par lot de %1 %2").arg(ressources->getQuantite())
                                   .arg(nomRegne(ressources->getRessource())), cadre);
        layout->addWidget(texte);
    } else if (const auto* objets = dynamic_cast<const ObjectifObjets*>(&objectif)) {
        QStringList noms;
        for (Object o : objets->getObjets())
            noms << nomObjet(o);
        const QString debut = objets->getObjets().size() == 2 ? "par paire : " : "par lot : ";
        layout->addWidget(new QLabel(debut + noms.join(", "), cadre));
    } else if (const auto* motif = dynamic_cast<const ObjectifMotif*>(&objectif)) {
        // Le motif est dessiné avec des petits carrés de la couleur du règne (y vers le haut)
        const auto& positions = motif->getPositions();
        const auto& regnes = motif->getRegnes();
        int minX = positions.front().first, maxY = positions.front().second;
        for (const auto& p : positions) {
            minX = std::min(minX, p.first);
            maxY = std::max(maxY, p.second);
        }
        QWidget* dessin = new QWidget(cadre);
        QGridLayout* grille = new QGridLayout(dessin);
        grille->setSpacing(2);
        grille->setContentsMargins(0, 0, 0, 0);
        for (size_t i = 0; i < positions.size(); ++i) {
            QLabel* carre = new QLabel(dessin);
            carre->setFixedSize(14, 14);
            carre->setStyleSheet(QString("background: %1; border: 1px solid #888888;").arg(couleurRegne(regnes[i])));
            carre->setToolTip(nomRegne(regnes[i]));
            grille->addWidget(carre, maxY - positions[i].second, positions[i].first - minX);
        }
        layout->addWidget(new QLabel("par motif :", cadre));
        layout->addWidget(dessin);
    }
    layout->addStretch();
    return cadre;
}

void VueObjectifs::mettreAJour(const Partie& partie) {
    vider(layoutCommuns);
    for (const Objectif* objectif : partie.getObjectifsCommuns())
        layoutCommuns->addWidget(creerVueObjectif(*objectif, this));

    vider(layoutSecret);
    const Joueur& joueur = partie.getJoueurCourant();
    lblSecret->setText("Objectif secret de " + QString::fromStdString(joueur.getNom()));
    if (joueur.getObjectifs().empty())
        layoutSecret->addWidget(new QLabel("pas encore choisi", this));
    else
        layoutSecret->addWidget(creerVueObjectif(*joueur.getObjectifs().front(), this));
}

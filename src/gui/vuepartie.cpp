#include "vuepartie.h"

VuePartie::VuePartie(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Codex Naturalis");
    resize(1100, 750);

    poolRessources = GameFactory::genererCartesRessources();
    poolDorures = GameFactory::genererCartesDorures();
    piocheRessource = new PiocheRessource(poolRessources);
    piocheDorure = new PiocheDorure(poolDorures);

    lblInfo = new QLabel("Sélectionne une carte dans ta main (en bas).", this);
    lblRessources = new QLabel(this);
    mettreAJourCompteurs();

    zonePlateau = new QScrollArea(this);
    zonePlateau->setWidgetResizable(true);
    conteneurGrille = new QWidget(zonePlateau);
    layoutGrille = new QGridLayout(conteneurGrille);
    zonePlateau->setWidget(conteneurGrille);

    QHBoxLayout* layoutMain = new QHBoxLayout();
    for (int i = 0; i < 3; ++i) {
        const CartePiochable* c = piocheRessource->piocher(0);
        VueCarte* vc = new VueCarte(c, true, this);
        cartesMain.push_back(vc);
        layoutMain->addWidget(vc);

        connect(vc, &VueCarte::carteClicked, this, &VuePartie::gererClicCarteMain);
    }

    btnRetourner = new QPushButton("Retourner la carte sélectionnée", this);
    btnQuitter = new QPushButton("Quitter", this);
    layoutMain->addWidget(btnRetourner);
    layoutMain->addWidget(btnQuitter);

    QVBoxLayout* layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->addWidget(lblInfo);
    layoutPrincipal->addWidget(lblRessources);
    layoutPrincipal->addWidget(zonePlateau, 1); // Le '1' donne tout l'espace libre au plateau
    layoutPrincipal->addLayout(layoutMain);

    connect(btnRetourner, &QPushButton::clicked, this, [this]() {
        if (indexCarteSelectionnee >= 0 && indexCarteSelectionnee < (int)cartesMain.size()) {
            VueCarte* vc = cartesMain[indexCarteSelectionnee];
            vc->setFaceRecto(!vc->isRecto());
        }
    });
    connect(btnQuitter, &QPushButton::clicked, this, &QWidget::close);

    selectionnerCarteMain(0);
}

void VuePartie::selectionnerCarteMain(int index) {
    indexCarteSelectionnee = index;
    for (int i = 0; i < (int)cartesMain.size(); ++i) {
        if (i == index) {
            cartesMain[i]->setStyleSheet(cartesMain[i]->styleSheet() + " QPushButton { border: 4px solid gold; }");
        } else {
            cartesMain[i]->rafraichirAffichage();
        }
    }
    lblInfo->setText(QString("Carte n°%1 sélectionnée dans la main.").arg(index + 1));
}

void VuePartie::gererClicCarteMain(VueCarte* vc) {
    for (int i = 0; i < (int)cartesMain.size(); ++i) {
        if (cartesMain[i] == vc) {
            selectionnerCarteMain(i);
            break;
        }
    }
}

void VuePartie::mettreAJourCompteurs() {
    QString texte = QString("Ressources — Champignon : %1 | Végétal : %2 | Animal : %3 | Insecte : %4   |   "
                            "Objets — Plume : %5 | Encrier : %6 | Parchemin : %7")
                        .arg(manuscrit.compter(Resource::CHAMPIGNON))
                        .arg(manuscrit.compter(Resource::VEGETAL))
                        .arg(manuscrit.compter(Resource::ANIMAL))
                        .arg(manuscrit.compter(Resource::INSECTE))
                        .arg(manuscrit.compter(Object::PLUME))
                        .arg(manuscrit.compter(Object::ENCRIER))
                        .arg(manuscrit.compter(Object::PARCHEMIN));
    lblRessources->setText(texte);
}
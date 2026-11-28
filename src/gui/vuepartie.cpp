#include "vuepartie.h"

VuePartie::VuePartie(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Codex Naturalis");
    resize(800, 600);

    titre = new QLabel("Bienvenue dans Codex Naturalis", this);
    carteTest = new VueCarte(nullptr, this);
    btnQuitter = new QPushButton("Quitter", this);
    layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->addWidget(titre);
    layoutPrincipal->addWidget(btnQuitter);

    connect(carteTest, &VueCarte::carteClicked, this, &VuePartie::gererClicCarte);
    connect(btnQuitter, &QPushButton::clicked, this, &QWidget::close);
}

void VuePartie::gererClicCarte(VueCarte* vc) {
    if (vc->getCarte() == nullptr) {
        titre->setText("Tu as cliqué sur une case vide !");
    } else {
        titre->setText("Tu as cliqué sur une carte !");
    }
}

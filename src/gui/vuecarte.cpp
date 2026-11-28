#include "vuecarte.h"

static QString ResourceStr(Resource r) {
    switch (r) {
    case Resource::VEGETAL:    return "Vég";
    case Resource::ANIMAL:     return "Ani";
    case Resource::CHAMPIGNON: return "Cha";
    case Resource::INSECTE:    return "Ins";
    default:                   return "";
    }
}

static QString ObjectStr(Object o) {
    switch (o) {
    case Object::PLUME:     return "Plu";
    case Object::ENCRIER:   return "Enc";
    case Object::PARCHEMIN: return "Par";
    default:                return "";
    }
}

static QString CoinStr(const Coin& coin) {
    if (!coin.isVisible()) return "X"; //Coin non recouvrable
    if (coin.getResource().has_value() && coin.getResource().value() != Resource::AUCUNE) {
        return ResourceStr(coin.getResource().value());
    }
    if (coin.getObjet().has_value() && coin.getObjet().value() != Object::AUCUN) {
        return ObjectStr(coin.getObjet().value());
    }
    return "·"; // Coin vide mais recouvrable
}

VueCarte::VueCarte(const Carte* c, bool recto, QWidget* parent): carte(c), QPushButton(parent), estRecto(recto) {
    setFixedSize(145, 95);
    rafraichirAffichage();

    connect(this, &QPushButton::clicked, this, [this]() {
        emit carteClicked(this);
    });
}


void VueCarte::setCarte(const Carte* c, bool recto) {
    carte = c;
    estRecto = recto;
    estSelectionnee = false;
    rafraichirAffichage();
}

void VueCarte::setFaceRecto(bool recto) {
    estRecto = recto;
    rafraichirAffichage();
}

void VueCarte::setSelected(bool selected) {
    estSelectionnee = selected;
    rafraichirAffichage();
}

void VueCarte::rafraichirAffichage() {
    if (carte == nullptr) {
        setText("Case vide");
        setStyleSheet("background-color: lightgray; border: 1px dashed gray; color: black;");
        return;
    }

    // 1 :Couleur et type selon le règne
    QString couleur = "#e6d8ad"; // Beige pour CarteDepart
    QString typeTexte = "Départ";

    if (const auto* cp = dynamic_cast<const CartePiochable*>(carte)) {
        typeTexte = dynamic_cast<const CarteDorure*>(carte) ? "Dorure" : "Ressource";
        switch (cp->getRegne()) {
        case Resource::VEGETAL:    couleur = "#a8e6cf"; break; // Vert
        case Resource::ANIMAL:     couleur = "#a8d8ea"; break; // Bleu
        case Resource::CHAMPIGNON: couleur = "#ffaaa5"; break; // Rouge
        case Resource::INSECTE:    couleur = "#d4a5ff"; break; // Violet
        default: break;
        }
    }
    // 2 : Lecture de la face (recto ou verso) et des 4 coins
    const Face& face = estRecto ? carte->getRecto() : carte->getVerso();
    QString hg = CoinStr(face.getCoin(PositionCoin::HG));
    QString hd = CoinStr(face.getCoin(PositionCoin::HD));
    QString bg = CoinStr(face.getCoin(PositionCoin::BG));
    QString bd = CoinStr(face.getCoin(PositionCoin::BD));

    // 3 : Ressources centrales
    QStringList centre;
    for (Resource r : face.getCentre()) {
        if (r != Resource::AUCUNE) {
            centre << ResourceStr(r);
        }
    }
    QString milieu = centre.isEmpty() ? typeTexte : centre.join(",");

    // 4 : Affichage sur 3 lignes et bordure de sélection
    QString texte = QString("[%1]      [%2]\n%3\n[%4]      [%5]")
                        .arg(hg, hd, milieu, bg, bd);
    setText(texte);

    QString bordure = estSelectionnee ? "3px solid black" : "1px solid #555";
    setStyleSheet(QString("background-color: %1; border: %2; font-weight: bold; color: black;")
                      .arg(couleur, bordure));
}

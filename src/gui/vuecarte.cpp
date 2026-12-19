#include "vuecarte.h"
#include "Regnes.h"
#include "cards/Face.h"

static QString ResourceStr(Resource r) {
    if (r == Resource::AUCUNE) return "";
    return QString::fromStdString(getInfoRegne(r).abreviation);
}

static QString ObjectStr(Object o) {
    if (o == Object::AUCUN) return "";
    return QString::fromStdString(getInfoObjet(o).abreviation);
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

VueCarte::VueCarte(const Carte* c, bool recto, QWidget* parent): QPushButton(parent), carte(c), estRecto(recto) {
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
    // getType() et getRegne() sont virtuelles : pas besoin de tester la classe de la carte
    QString couleur = "#e6d8ad"; // Beige pour la carte de départ (pas de règne)
    QString typeTexte = QString::fromStdString(carte->getType());
    if (carte->getRegne() != Resource::AUCUNE)
        couleur = QString::fromStdString(getInfoRegne(carte->getRegne()).couleur);
    // 2 : Lecture de la face (recto ou verso) et des 4 coins
    // 2 : Lecture de la face (recto ou verso) et des 4 coins
    const Face& face = estRecto ? carte->getRecto() : carte->getVerso();
    QString hg = coinsRecouverts[0] ? "xx" : CoinStr(face.getCoin(PositionCoin::HG));
    QString hd = coinsRecouverts[1] ? "xx" : CoinStr(face.getCoin(PositionCoin::HD));
    QString bg = coinsRecouverts[2] ? "xx" : CoinStr(face.getCoin(PositionCoin::BG));
    QString bd = coinsRecouverts[3] ? "xx" : CoinStr(face.getCoin(PositionCoin::BD));

    // 3 : Ressources centrales
    QStringList centre;
    for (Resource r : face.getCentre()) {
        if (r != Resource::AUCUNE) {
            centre << ResourceStr(r);
        }
    }
    QString milieu = centre.isEmpty() ? typeTexte : centre.join(",");

    int pts = face.getValeurPoints();
    if (pts > 0) {
        milieu += QString(" (%1 pts)").arg(pts);
    }

    if (!face.getCout().empty()) {
        QStringList couts;
        for (Resource res : face.getCout()) {
            couts << ResourceStr(res);
        }
        milieu += "\nCoût : " + couts.join(" ");
    }

    // 4 : Affichage sur 3 lignes et bordure de sélection

    // 4 : Affichage sur 3 lignes et bordure de sélection
    QString texte = QString("[%1]      [%2]\n%3\n[%4]      [%5]")
                        .arg(hg, hd, milieu, bg, bd);
    setText(texte);

    QString bordure = estSelectionnee ? "3px solid black" : "1px solid #555";
    setStyleSheet(QString("background-color: %1; border: %2; font-weight: bold; color: black;")
                      .arg(couleur, bordure));
}

void VueCarte::setCoinsRecouverts(const std::array<bool, 4>& recouverts) {
    coinsRecouverts = recouverts;
    rafraichirAffichage();
}


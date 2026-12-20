#include "vuecarte.h"
#include "Regnes.h"
#include "cards/Face.h"

//convertit une ressource en son abréviation d'affichage
static QString ResourceStr(Resource r) {
    if (r == Resource::AUCUNE) return "";
    return QString::fromStdString(getInfoRegne(r).abreviation);
}

//convertit un objet en son abréviation d'affichage
static QString ObjectStr(Object o) {
    if (o == Object::AUCUN) return "";
    return QString::fromStdString(getInfoObjet(o).abreviation);
}

//renvoie le symbole texte correspondant au contenu d'un coin
static QString CoinStr(const Coin& coin) {
    if (!coin.isVisible()) return "X"; //coin non recouvrable
    if (coin.getResource().has_value() && coin.getResource().value() != Resource::AUCUNE) {
        return ResourceStr(coin.getResource().value());
    }
    if (coin.getObjet().has_value() && coin.getObjet().value() != Object::AUCUN) {
        return ObjectStr(coin.getObjet().value());
    }
    return "·"; //coin vide mais recouvrable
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
    QString couleur = "#eeeeee"; // gris clair pour la carte de départ (pas de règne)
    QString typeTexte = QString::fromStdString(carte->getType());
    if (carte->getRegne() != Resource::AUCUNE)
        couleur = QString::fromStdString(getInfoRegne(carte->getRegne()).couleur);
    // 2 : Lecture de la face (recto ou verso) et des 4 coins
    const Face* ptrFace;
    if (estRecto) {
        ptrFace = &carte->getRecto();
    } else {
        ptrFace = &carte->getVerso();
    }
    const Face& face = *ptrFace;
    QString hg = CoinStr(face.getCoin(PositionCoin::HG));
    if (coinsRecouverts[0]) hg = " ";
    QString hd = CoinStr(face.getCoin(PositionCoin::HD));
    if (coinsRecouverts[1]) hd = " ";
    QString bg = CoinStr(face.getCoin(PositionCoin::BG));
    if (coinsRecouverts[2]) bg = " ";
    QString bd = CoinStr(face.getCoin(PositionCoin::BD));
    if (coinsRecouverts[3]) bd = " ";

    // 3 : Ressources centrales
    QStringList centre;
    for (Resource r : face.getCentre()) {
        if (r != Resource::AUCUNE) {
            centre << ResourceStr(r);
        }
    }
    QString milieu;
    if (centre.isEmpty()) {
        milieu = typeTexte;
    } else {
        milieu = centre.join(",");
    }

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
    QString texte = "[" + hg + "]      [" + hd + "]\n"
                    + milieu + "\n"
                    + "[" + bg + "]      [" + bd + "]";
    setText(texte);

    QString bordure;
    if (estSelectionnee) {
        bordure = "3px solid black";
    } else {
        bordure = "1px solid #555";
    }

    setStyleSheet("background-color: " + couleur + "; border: " + bordure + "; font-weight: bold; color: black;");
}

void VueCarte::setCoinsRecouverts(const std::array<bool, 4>& recouverts) {
    coinsRecouverts = recouverts;
    rafraichirAffichage();
}


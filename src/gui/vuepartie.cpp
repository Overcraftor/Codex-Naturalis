#include "vuepartie.h"
#include "Regnes.h"

#include "players/Joueur.h"
#include "vuefinpartie.h"

#include <QMessageBox>
#include <QButtonGroup>
#include <QRadioButton>
#include <array>


VuePartie::VuePartie(Partie& partie, QWidget* parent) : QWidget(parent), partie(partie) {
    setWindowTitle("Codex Naturalis");
    resize(1100, 750);

    lblInfo = new QLabel("Sélectionne une carte dans ta main (en bas)", this);
    lblRessources = new QLabel(this);

    //si c'est le début de la partie, alors choix carte de départ et objectif secret
    if (partie.getPhase() == Phase::MISE_EN_PLACE) {
        executerMiseEnPlace();
    }

    mettreAJourCompteurs();

    //zone défilante avec le manuscrit
    zonePlateau = new QScrollArea(this);
    zonePlateau->setWidgetResizable(true);
    conteneurGrille = new QWidget(zonePlateau);
    layoutGrille = new QGridLayout(conteneurGrille);
    zonePlateau->setWidget(conteneurGrille);

    layoutMain = new QHBoxLayout();



    //boutons d'action
    btnRetourner = new QPushButton("Retourner la carte sélectionnée", this);
    btnQuitter = new QPushButton("Quitter", this);

    QHBoxLayout* layoutBas = new QHBoxLayout();
    layoutBas->addLayout(layoutMain);
    layoutBas->addWidget(btnRetourner);
    layoutBas->addWidget(btnQuitter);

    //colonne de gauche : infos, ressources, plateau et main
    QVBoxLayout* colonneGauche = new QVBoxLayout();
    colonneGauche->addWidget(lblInfo);
    colonneGauche->addWidget(lblRessources);
    colonneGauche->addWidget(zonePlateau, 1);
    colonneGauche->addLayout(layoutBas);

    //colonne de droite : scores, objectifs, encart Tybor et pioches
    vueScores = new VueScores(this);
    vueObjectifs = new VueObjectifs(this);
    vueScores->mettreAJour(partie);
    vueObjectifs->mettreAJour(partie);

    QVBoxLayout* colonneDroite = new QVBoxLayout();
    colonneDroite->addWidget(vueScores);
    colonneDroite->addWidget(vueObjectifs);

    //encart visible seulement en mode solo
    lblTybor = new QLabel(this);
    lblTybor->setStyleSheet("background-color: #f0f4f8; color: black; padding: 6px; border: 1px solid #ccc; border-radius: 4px;");
    lblTybor->setVisible(partie.getNbAdversaires() > 0);
    colonneDroite->addWidget(lblTybor);

    // pioche Ressources (1 carte sommet verso + 2 cartes visibles recto)
    QHBoxLayout* ligneRes = new QHBoxLayout();
    sommetRessource = new VueCarte(nullptr, false, this);
    ligneRes->addWidget(sommetRessource);
    connect(sommetRessource, &VueCarte::carteClicked, this, [this]() {
        gererPiocheSommet(TypePioche::RESSOURCE);
    });
    for (int i = 0; i < 2; i++) {
        visiblesRessource[i] = new VueCarte(nullptr, true, this);
        ligneRes->addWidget(visiblesRessource[i]);
        connect(visiblesRessource[i], &VueCarte::carteClicked, this, [this, i]() {
            gererPiocheVisible(TypePioche::RESSOURCE, i);
        });
    }
    colonneDroite->addLayout(ligneRes);

    // pioche Dorures (1 carte sommet verso + 2 cartes visibles recto)
    QHBoxLayout* ligneDor = new QHBoxLayout();
    sommetDorure = new VueCarte(nullptr, false, this);
    ligneDor->addWidget(sommetDorure);
    connect(sommetDorure, &VueCarte::carteClicked, this, [this]() {
        gererPiocheSommet(TypePioche::DORURE);
    });
    for (int i = 0; i < 2; i++) {
        visiblesDorure[i] = new VueCarte(nullptr, true, this);
        ligneDor->addWidget(visiblesDorure[i]);
        connect(visiblesDorure[i], &VueCarte::carteClicked, this, [this, i]() {
            gererPiocheVisible(TypePioche::DORURE, i);
        });
    }
    colonneDroite->addLayout(ligneDor);


    //assemblage des deux colonnes
    QHBoxLayout* layoutPrincipal = new QHBoxLayout(this);
    layoutPrincipal->addLayout(colonneGauche, 1);
    layoutPrincipal->addLayout(colonneDroite);

    connect(btnRetourner, &QPushButton::clicked, this, [this]() {
        if (indexCarteSelectionnee >= 0 && indexCarteSelectionnee < (int)cartesMain.size()) {
            VueCarte* vc = cartesMain[indexCarteSelectionnee];
            vc->setFaceRecto(!vc->isRecto());
            rafraichirPlateau();
        }
    });
    connect(btnQuitter, &QPushButton::clicked, this, &QWidget::close);

    rafraichirTout();
}

void VuePartie::selectionnerCarteMain(int index) {
    indexCarteSelectionnee = index;
    //met en surbrillance la carte selectionnée
    for (int i = 0; i < (int)cartesMain.size(); ++i) {
        cartesMain[i]->setSelected(i == index);
    }
    rafraichirPlateau(); //recalcule les cases valides pour cette carte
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
    //affiche le nombre de ressources et objets visible sur le manuscrit
    const Manuscrit& manuscrit = partie.getJoueurCourant().getManuscrit();
    QStringList ressources;
    for (const InfoRegne& info : getRegnes())
        ressources << QString::fromStdString(info.nom) + " : " + QString::number(manuscrit.compter(info.regne));
    QStringList objets;
    for (const InfoObjet& info : getObjets())
        objets << QString::fromStdString(info.nom) + " : " + QString::number(manuscrit.compter(info.objet));
    QString texte = "Ressources — " + ressources.join(" | ") + "   |   Objets — " + objets.join(" | ");
    lblRessources->setText(texte);
}


void VuePartie::rafraichirPlateau() {
    // vide l'ancienne grille
    while (QLayoutItem* item = layoutGrille->takeAt(0)) {
        delete item->widget();
        delete item;
    }

    const Manuscrit& manuscrit = partie.getJoueurCourant().getManuscrit();
    const auto& grille = manuscrit.getGrille();
    if (grille.empty()) return;

    //calcule les bornes min et max + 1 case de marge autour pour les endroits libres
    int minX = 0, maxX = 0, minY = 0, maxY = 0;
    for (const auto& [pos, _] : grille) {
        const auto& [x, y] = pos;
        minX = std::min(minX, x);
        maxX = std::max(maxX, x);
        minY = std::min(minY, y);
        maxY = std::max(maxY, y);
    }
    minX--; maxX++; minY--; maxY++;

    // récupére la carte et la face sélectionnée en main
    const CartePiochable* carteActive = nullptr;
    bool rectoActive = true;

    if (partie.getPhase() == Phase::POSE && indexCarteSelectionnee >= 0 && indexCarteSelectionnee < (int)cartesMain.size()) {
        carteActive = static_cast<const CartePiochable*>(cartesMain[indexCarteSelectionnee]->getCarte());
        rectoActive = cartesMain[indexCarteSelectionnee]->isRecto();
    }

    //remplit la grille
    for (int y = maxY; y >= minY; y--) {
        for (int x = minX; x <= maxX; x++) {
            int row = maxY - y;
            int col = x - minX;

            auto placement = manuscrit.getPlacement(x, y);
            if (placement.has_value()) {
                VueCarte* vc = new VueCarte(placement->carte, placement->recto, conteneurGrille);
                vc->setEnabled(false); // Déjà posée

                auto estRecouvert = [&](int vx, int vy) {
                    auto voisin = manuscrit.getPlacement(vx, vy);
                    return voisin.has_value() && voisin->ordre > placement->ordre;
                };

                std::array<bool, 4> recouverts = {
                    estRecouvert(x - 1, y + 1), // 0 : Haut-Gauche
                    estRecouvert(x + 1, y + 1), // 1 : Haut-Droite
                    estRecouvert(x - 1, y - 1), // 2 : Bas-Gauche
                    estRecouvert(x + 1, y - 1)  // 3 : Bas-Droite
                };
                vc->setCoinsRecouverts(recouverts);

                layoutGrille->addWidget(vc, row, col);
            }
            else if (carteActive != nullptr && manuscrit.peutPoser(*carteActive, rectoActive, x, y)) {
                QPushButton* btnCase = new QPushButton("+ (" + QString::number(x) + ", " + QString::number(y) + ")", conteneurGrille);
                btnCase->setFixedSize(145, 95);
                btnCase->setStyleSheet("border: 2px dashed #1f4e79; color: #1f4e79; font-weight: bold;");
                layoutGrille->addWidget(btnCase, row, col);

                connect(btnCase, &QPushButton::clicked, this, [this, x, y]() {
                    gererClicCasePlateau(x, y);
                });
            }
        }
    }
}

void VuePartie::gererClicCasePlateau(int x, int y) {
    if (partie.getPhase() != Phase::POSE) return;

    bool recto = cartesMain[indexCarteSelectionnee]->isRecto();
    try {
        partie.poser(indexCarteSelectionnee, recto, x, y);
        rafraichirTout();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Placement invalide", e.what());
    }
}

void VuePartie::rafraichirMain() {
    //vide l'ancienne main
    while (QLayoutItem* item = layoutMain->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    cartesMain.clear();

    const auto& mainJoueur = partie.getJoueurCourant().getMain();
    for (size_t i = 0; i < mainJoueur.size(); ++i) {
        VueCarte* vc = new VueCarte(mainJoueur[i], true, this);
        cartesMain.push_back(vc);
        layoutMain->addWidget(vc);
        connect(vc, &VueCarte::carteClicked, this, &VuePartie::gererClicCarteMain);
    }

    if (!cartesMain.empty()) {
        if (indexCarteSelectionnee < 0 || indexCarteSelectionnee >= (int)cartesMain.size()) {
            indexCarteSelectionnee = 0;
        }
        selectionnerCarteMain(indexCarteSelectionnee);
    } else {
        indexCarteSelectionnee = -1;
    }

    bool peutRetourner = (partie.getPhase() == Phase::POSE && !cartesMain.empty());
    btnRetourner->setEnabled(peutRetourner);
}



void VuePartie::rafraichirPioches() {
    bool peutPiocher = (partie.getPhase() == Phase::PIOCHE);

    // Pioche Ressources
    const Pioche& pRes = partie.getPiocheRessource();
    sommetRessource->setCarte(pRes.getSommet(), false);
    sommetRessource->setEnabled(peutPiocher && pRes.getNbReserve() > 0);

    const auto& visRes = pRes.getVisibles();
    for (int i = 0; i < 2; i++) {
        if (i < (int)visRes.size()) {
            visiblesRessource[i]->setCarte(visRes[i], true);
            visiblesRessource[i]->setEnabled(peutPiocher);
        } else {
            visiblesRessource[i]->setCarte(nullptr, true);
            visiblesRessource[i]->setEnabled(false);
        }
    }

    // Pioche Dorures
    const Pioche& pDor = partie.getPiocheDorure();
    sommetDorure->setCarte(pDor.getSommet(), false);
    sommetDorure->setEnabled(peutPiocher && pDor.getNbReserve() > 0);

    const auto& visDor = pDor.getVisibles();
    for (int i = 0; i < 2; i++) {
        if (i < (int)visDor.size()) {
            visiblesDorure[i]->setCarte(visDor[i], true);
            visiblesDorure[i]->setEnabled(peutPiocher);
        } else {
            visiblesDorure[i]->setCarte(nullptr, true);
            visiblesDorure[i]->setEnabled(false);
        }
    }
}

void VuePartie::rafraichirTout() {
    // Message selon la phase de jeu
    QString nom = QString::fromStdString(partie.getJoueurCourant().getNom());
    if (partie.getPhase() == Phase::POSE)
        lblInfo->setText("Tour de " + nom + " : Pose une carte sur une case (+)");
    else if (partie.getPhase() == Phase::PIOCHE)
        lblInfo->setText("Tour de " + nom + " : Pioche une carte à droite");
    else if (partie.getPhase() == Phase::TERMINEE) {
        lblInfo->setText("Partie terminée !");
        Partie::supprimerSauvegarde("sauvegarde.json");
    }

    vueScores->mettreAJour(partie);
    vueObjectifs->mettreAJour(partie);
    mettreAJourCompteurs();
    rafraichirMain();
    rafraichirPlateau();
    rafraichirPioches();

    // Résumé de fin de partie
    if (partie.getPhase() == Phase::TERMINEE) {
        VueFinPartie fenetreFin(partie, this);
        fenetreFin.exec();

        if (fenetreFin.isNouvellePartie()) {
            emit retourAccueil();
            return;
        }
    }
}

void VuePartie::gererPiocheVisible(TypePioche type, int index) {
    try {
        int scoreAvant = 0;
        if (partie.getNbAdversaires() > 0) {
            scoreAvant = partie.getAdversaire(0).getScore();
        }
        partie.piocherVisible(type, index);
        //sauvegarde automatique après chaque tour complet, sinon suppression
        if (partie.getPhase() != Phase::TERMINEE) {
            partie.sauvegarder("sauvegarde.json");
        } else {
            Partie::supprimerSauvegarde("sauvegarde.json");
        }
        rafraichirTout();
        afficherTourTybor(scoreAvant);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Action impossible", e.what());
    }
}

void VuePartie::gererPiocheSommet(TypePioche type) {
    try {
        int scoreAvant = 0;
        if (partie.getNbAdversaires() > 0) {
            scoreAvant = partie.getAdversaire(0).getScore();
        }
        partie.piocherSommet(type);
        //sauvegarde automatique après chaque tour complet, sinon suppression
        if (partie.getPhase() != Phase::TERMINEE) {
            partie.sauvegarder("sauvegarde.json");
        } else {
            Partie::supprimerSauvegarde("sauvegarde.json");
        }
        rafraichirTout();
        afficherTourTybor(scoreAvant);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Action impossible", e.what());
    }
}


void VuePartie::executerMiseEnPlace() {
    for (int i = 0; i < partie.getNbJoueurs(); i++) {
        const Joueur& joueur = partie.getJoueur(i);
        const CarteDepart& depart = partie.getCarteDepart(i);

        QDialog dlg(this);
        dlg.setWindowTitle("Mise en place : " + QString::fromStdString(joueur.getNom()));
        dlg.setModal(true);

        QVBoxLayout* layout = new QVBoxLayout(&dlg);
        layout->addWidget(new QLabel("<b>" + QString::fromStdString(joueur.getNom()) + "</b> : Prépare ta partie :", &dlg));

        // 1. Choix de la face de la carte de départ (Recto ou Verso)
        layout->addWidget(new QLabel("1. Choisis la face de ta carte de départ :", &dlg));
        QButtonGroup groupeFace(&dlg);
        QHBoxLayout* layoutDepart = new QHBoxLayout();

        QVBoxLayout* colRecto = new QVBoxLayout();
        QRadioButton* radioRecto = new QRadioButton("Face Recto", &dlg);
        radioRecto->setChecked(true);
        groupeFace.addButton(radioRecto, 1);
        colRecto->addWidget(radioRecto);
        colRecto->addWidget(new VueCarte(&depart, true, &dlg));

        QVBoxLayout* colVerso = new QVBoxLayout();
        QRadioButton* radioVerso = new QRadioButton("Face Verso", &dlg);
        groupeFace.addButton(radioVerso, 0);
        colVerso->addWidget(radioVerso);
        colVerso->addWidget(new VueCarte(&depart, false, &dlg));

        layoutDepart->addLayout(colRecto);
        layoutDepart->addLayout(colVerso);
        layout->addLayout(layoutDepart);

        // 2. Choix de l'objectif secret
        layout->addWidget(new QLabel("2. Choisis ton objectif secret :", &dlg));
        QButtonGroup groupeObj(&dlg);
        for (int c = 0; c < 2; ++c) {
            QHBoxLayout* ligneObj = new QHBoxLayout();
            QRadioButton* radioObj = new QRadioButton("Option " + QString::number(c + 1), &dlg);
            if (c == 0) radioObj->setChecked(true);
            groupeObj.addButton(radioObj, c);

            ligneObj->addWidget(radioObj);
            ligneObj->addWidget(VueObjectifs::creerVueObjectif(partie.getObjectifPropose(i, c), &dlg), 1);
            layout->addLayout(ligneObj);
        }

        // 3. Bouton de validation
        QPushButton* btnValider = new QPushButton("Valider", &dlg);
        layout->addWidget(btnValider);
        connect(btnValider, &QPushButton::clicked, &dlg, &QDialog::accept);

        dlg.exec();

        // 4. Enregistrement des choix
        bool choixRecto = (groupeFace.checkedId() == 1);
        int choixObj = groupeObj.checkedId();
        partie.choisirFaceDepart(i, choixRecto);
        partie.choisirObjectifSecret(i, choixObj);
    }

    partie.commencer();
}

void VuePartie::afficherTourTybor(int scoreAvant) {
    if (partie.getNbAdversaires() == 0) return;

    const Participant& tybor = partie.getAdversaire(0);
    int gain = static_cast<int>(tybor.getScore()) - scoreAvant;

    QString pluriel = "";
    if (gain > 1) {
        pluriel = "s";
    }

    lblTybor->setText("<b>" + QString::fromStdString(tybor.getNom()) + "</b><br>"
                      + "Dernier tour : +" + QString::number(gain) + " pt" + pluriel + "<br>"
                      + "Total : " + QString::number(tybor.getScore()) + " pts");
}
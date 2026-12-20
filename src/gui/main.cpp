#include <QApplication>
#include <QMessageBox>
#include <QPalette>
#include <QStyleFactory>
#include "vuepartie.h"
#include "vueparametres.h"
#include "engine/Partie.h"
#include "players/Tybor.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // même apparence partout (Windows, Mac, Linux, mode sombre) : fond blanc et texte noir
    app.setStyle(QStyleFactory::create("Fusion"));
    QPalette palette;
    palette.setColor(QPalette::Window, Qt::white);
    palette.setColor(QPalette::WindowText, Qt::black);
    palette.setColor(QPalette::Base, Qt::white);
    palette.setColor(QPalette::Text, Qt::black);
    palette.setColor(QPalette::Button, QColor("#f2f2f2"));
    palette.setColor(QPalette::ButtonText, Qt::black);
    palette.setColor(QPalette::ToolTipBase, Qt::white);
    palette.setColor(QPalette::ToolTipText, Qt::black);
    app.setPalette(palette);
    const std::string fichierSave = "sauvegarde.json";

    //boucle principale : permet de revenir à l'écran d'accueil pour relancer une partie
    bool rejouer = true;
    while (rejouer) {
        rejouer = false;

        //active Reprendre seulement si un fichier de sauvegarde existe
        VueParametres parametres(Partie::sauvegardeExiste(fichierSave));
        if (parametres.exec() != QDialog::Accepted)
            break;

        Partie* partieEnCours = nullptr;
        if (parametres.isReprise()) {
            //chargement de la partie sauvegardée
            try {
                Participant* adversaire = nullptr;
                if (Partie::sauvegardeEnSolo(fichierSave))
                    adversaire = new Tybor(parametres.isTyborDifficile());
                partieEnCours = Partie::charger(fichierSave, adversaire);
            } catch (const std::exception& e) {
                QMessageBox::critical(nullptr, "Erreur de chargement", e.what());
                continue; // retourne à l'accueil
            }
        } else {
            //crée une nouvelle partie
            Participant* adversaire = nullptr;
            if (parametres.getNoms().size() == 1)
                adversaire = new Tybor(parametres.isTyborDifficile());
            partieEnCours = new Partie(parametres.getNoms(), adversaire);
        }

        //lancement de la fenêtre de jeu
        VuePartie partie(*partieEnCours);
        QObject::connect(&partie, &VuePartie::retourAccueil, &app, [&]() {
            rejouer = true;
            partie.close();
        });
        partie.show();

        app.exec();
        delete partieEnCours; //libere la partie créée
    }

    return 0;
}
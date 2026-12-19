#include <QApplication>
#include "vuepartie.h"
#include "vueparametres.h"
#include "engine/Partie.h"
#include "players/Tybor.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    bool rejouer = true;
    while (rejouer) {
        rejouer = false; // Par défaut, quitter la fenêtre arrête le programme

        // TODO : passer vrai quand la sauvegarde existera (fichier de sauvegarde présent)
        VueParametres parametres(false);
        if (parametres.exec() != QDialog::Accepted)
            break; // Quitte la boucle si l'utilisateur annule/ferme l'accueil

        // TODO (sauvegarde) : si parametres.isReprise(), charger la partie sauvegardée

        // L'interface choisit l'adversaire du mode solo : pour une autre IA, changer seulement cette ligne
        Participant* adversaire = nullptr;
        if (parametres.getNoms().size() == 1)
            adversaire = new Tybor(parametres.isTyborDifficile());
        Partie partieEnCours(parametres.getNoms(), adversaire);   // Partie détruira l'adversaire

        VuePartie partie(partieEnCours);
        QObject::connect(&partie, &VuePartie::retourAccueil, &app, [&]() {
            rejouer = true;
            partie.close();
        });
        partie.show();

        app.exec();
    }

    return 0;
}
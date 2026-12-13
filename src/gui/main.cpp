#include <QApplication>
#include "vuepartie.h"
#include "vueparametres.h"
#include "engine/Partie.h"
#include "players/Tybor.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // TODO : passer vrai quand la sauvegarde existera (fichier de sauvegarde présent)
    VueParametres parametres(false);
    if (parametres.exec() != QDialog::Accepted)
        return 0;

    // TODO (sauvegarde) : si parametres.isReprise(), charger la partie sauvegardée

    // L'interface choisit l'adversaire du mode solo : pour une autre IA, changer seulement cette ligne
    Participant* adversaire = nullptr;
    if (parametres.getNoms().size() == 1)
        adversaire = new Tybor(parametres.isTyborDifficile());
    Partie partieEnCours(parametres.getNoms(), adversaire);   // Partie détruira l'adversaire

    // TODO : donner partieEnCours (par référence) à VuePartie quand elle sera branchée sur Partie
    VuePartie partie(partieEnCours);
    partie.show();

    return app.exec();
}

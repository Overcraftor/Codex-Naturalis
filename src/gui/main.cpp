#include <QApplication>
#include <memory>
#include "vuepartie.h"
#include "vueparametres.h"
#include "engine/Partie.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // TODO : passer vrai quand la sauvegarde existera (fichier de sauvegarde présent)
    VueParametres parametres(false);
    if (parametres.exec() != QDialog::Accepted)
        return 0;

    std::unique_ptr<Partie> partieEnCours;
    if (parametres.isReprise()) {
        // TODO : charger la partie sauvegardée
    } else {
        partieEnCours = std::make_unique<Partie>(parametres.getNoms(), parametres.isTyborDifficile());
    }

    // TODO : donner partieEnCours à VuePartie quand elle sera branchée sur Partie
    VuePartie partie;
    partie.show();

    return app.exec();
}

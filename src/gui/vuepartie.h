#ifndef VUEPARTIE_H
#define VUEPARTIE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include "vuecarte.h"

class VuePartie : public QWidget {
    Q_OBJECT
public:
    explicit VuePartie(QWidget* parent = nullptr);

private:
    QLabel* titre;
    VueCarte* carteTest;
    QPushButton* btnQuitter;
    QVBoxLayout* layoutPrincipal;

private slots:
    void gererClicCarte(VueCarte* vc);
};

#endif // VUEPARTIE_H
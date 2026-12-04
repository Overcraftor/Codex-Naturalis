#pragma once

#include <iosfwd>

namespace Console {

// Lance une partie complète en mode console (saisie des joueurs, mise en place, tours, résultats).
void lancer(std::istream& in, std::ostream& out);

}

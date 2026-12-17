//
// Created by Kenza B on 01/12/2026.
//

#include "menu_cli.h"
#include <iostream>
#include <string>

int main()
{
    // DOSSIER_PROJET est défini par CMake : data/ et output/ sont trouvés
    // quel que soit le dossier d'où le programme est lancé.
    const std::string dossierProjet {DOSSIER_PROJET};
    menu_cli menu {std::cin, std::cout, dossierProjet + "/data/", dossierProjet + "/output/"};
    menu.executer();
    return 0;
}

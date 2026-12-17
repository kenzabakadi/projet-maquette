//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_MENU_CLI_H
#define PROJET_MAQUETTE_MENU_CLI_H

#include "maquette.h"
#include <istream>
#include <ostream>
#include <string>


// Menu en mode texte : lit les choix sur un flot d'entrée et écrit sur un flot de sortie
// (std::cin / std::cout dans le programme, des stringstream dans les tests).
class menu_cli
{
public:
    menu_cli(std::istream& entree, std::ostream& sortie,
             const std::string& dossierDonnees, const std::string& dossierSorties);

    void executer();

private:
    void afficher_menu();
    void charger();
    void afficher();
    void ajouter_ue();
    void enlever_ue();
    void sauvegarder();

    std::string demander_texte(const std::string& question);
    int demander_entier(const std::string& question);
    double demander_reel(const std::string& question);
    NumeroSemestre demander_semestre();

    std::istream& d_entree;
    std::ostream& d_sortie;
    std::string d_dossierDonnees;
    std::string d_dossierSorties;
    maquette d_maquette;
};


#endif //PROJET_MAQUETTE_MENU_CLI_H

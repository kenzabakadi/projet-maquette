//
// Created by Kenza B on 01/12/2026.
//

#include "menu_cli.h"
#include "afficheur_texte.h"
#include "gestionnaire_fichier.h"
#include "ue_simple.h"
#include <fstream>
#include <memory>
#include <stdexcept>

namespace
{

// Levée quand l'utilisateur tape une valeur incorrecte : l'action en cours est abandonnée.
class saisie_invalide : public std::runtime_error
{
public:
    explicit saisie_invalide(const std::string& message) : std::runtime_error{message} {}
};

// Levée quand le flot d'entrée est terminé : le menu s'arrête.
class fin_de_saisie : public std::runtime_error
{
public:
    fin_de_saisie() : std::runtime_error{"fin de saisie"} {}
};

} // namespace

menu_cli::menu_cli(std::istream& entree, std::ostream& sortie,
                   const std::string& dossierDonnees, const std::string& dossierSorties) :
    d_entree{entree}, d_sortie{sortie},
    d_dossierDonnees{dossierDonnees}, d_dossierSorties{dossierSorties},
    d_maquette{"Maquette sans titre", "Semestre 1", "Semestre 2"}
{
}

void menu_cli::executer()
{
    try
    {
        while (true)
        {
            afficher_menu();
            const std::string choix {demander_texte("Votre choix : ")};
            try
            {
                if (choix == "0")
                {
                    break;
                }
                else if (choix == "1")
                {
                    charger();
                }
                else if (choix == "2")
                {
                    afficher();
                }
                else if (choix == "3")
                {
                    ajouter_ue();
                }
                else if (choix == "4")
                {
                    enlever_ue();
                }
                else if (choix == "5")
                {
                    sauvegarder();
                }
                else
                {
                    d_sortie << "Choix invalide.\n";
                }
            }
            catch (const saisie_invalide& e)
            {
                d_sortie << "Saisie invalide : " << e.what() << '\n';
            }
        }
    }
    catch (const fin_de_saisie&)
    {
        // plus rien à lire : on quitte comme avec le choix 0
    }
    d_sortie << "Au revoir.\n";
}

void menu_cli::afficher_menu()
{
    d_sortie << "\n=== Maquette : " << d_maquette.intitule() << " ===\n"
             << "1. Charger une maquette (fichier du dossier data/)\n"
             << "2. Afficher la maquette\n"
             << "3. Ajouter une UE simple\n"
             << "4. Enlever une UE\n"
             << "5. Sauvegarder la maquette (fichier du dossier output/)\n"
             << "0. Quitter\n";
}

void menu_cli::charger()
{
    const std::string nom {demander_texte("Nom du fichier : ")};
    std::ifstream fichier {d_dossierDonnees + nom};
    if (!fichier.is_open())
    {
        d_sortie << "Impossible d'ouvrir le fichier " << nom << ".\n";
        return;
    }
    try
    {
        d_maquette = gestionnaire_fichier::chargeMaquette(fichier);
        d_sortie << "Maquette chargée.\n";
    }
    catch (const std::exception& e)
    {
        // la maquette en cours n'est pas modifiée
        d_sortie << "Fichier incorrect : " << e.what() << '\n';
    }
}

void menu_cli::afficher()
{
    afficheur_texte a {d_sortie};
    d_maquette.afficher(a);
}

void menu_cli::ajouter_ue()
{
    const NumeroSemestre numero {demander_semestre()};
    const std::string code {demander_texte("Code (vide possible) : ")};
    const std::string intitule {demander_texte("Intitulé : ")};
    const int ects {demander_entier("Crédits ECTS : ")};
    const double coefficient {demander_reel("Coefficient : ")};
    const int ci {demander_entier("Heures de CI : ")};
    const int cm {demander_entier("Heures de CM : ")};
    const int td {demander_entier("Heures de TD : ")};
    const int tp {demander_entier("Heures de TP : ")};

    d_maquette.ajouteUE(numero, std::make_unique<ue_simple>(code, intitule, ects, coefficient,
                                                            heures{ci, cm, td, tp}));
    d_sortie << "UE ajoutée.\n";
}

void menu_cli::enlever_ue()
{
    const NumeroSemestre numero {demander_semestre()};
    const std::string intitule {demander_texte("Intitulé de l'UE à enlever : ")};

    const int nombreAvant {d_maquette.semestreNumero(numero).nombre_ue()};
    d_maquette.enleveUE(numero, intitule);
    if (d_maquette.semestreNumero(numero).nombre_ue() < nombreAvant)
    {
        d_sortie << "UE enlevée.\n";
    }
    else
    {
        d_sortie << "Aucune UE de ce nom dans ce semestre.\n";
    }
}

void menu_cli::sauvegarder()
{
    const std::string nom {demander_texte("Nom du fichier : ")};
    std::ofstream fichier {d_dossierSorties + nom};
    if (!fichier.is_open())
    {
        d_sortie << "Impossible de créer le fichier " << nom << ".\n";
        return;
    }
    gestionnaire_fichier::sauvegardeMaquette(d_maquette, fichier);
    d_sortie << "Maquette sauvegardée dans output/" << nom << ".\n";
}

std::string menu_cli::demander_texte(const std::string& question)
{
    d_sortie << question;
    std::string reponse;
    if (!std::getline(d_entree, reponse))
    {
        throw fin_de_saisie{};
    }
    return reponse;
}

int menu_cli::demander_entier(const std::string& question)
{
    const std::string reponse {demander_texte(question)};
    try
    {
        std::size_t lus {0};
        const int valeur {std::stoi(reponse, &lus)};
        if (lus != reponse.size() || valeur < 0)
        {
            throw saisie_invalide{"entier positif attendu"};
        }
        return valeur;
    }
    catch (const std::logic_error&)
    {
        throw saisie_invalide{"entier positif attendu"};
    }
}

double menu_cli::demander_reel(const std::string& question)
{
    std::string reponse {demander_texte(question)};
    for (char& c : reponse)
    {
        if (c == ',')
        {
            c = '.';   // on accepte aussi la virgule française : 6,5
        }
    }
    try
    {
        std::size_t lus {0};
        const double valeur {std::stod(reponse, &lus)};
        if (lus != reponse.size() || valeur < 0)
        {
            throw saisie_invalide{"nombre positif attendu"};
        }
        return valeur;
    }
    catch (const std::logic_error&)
    {
        throw saisie_invalide{"nombre positif attendu"};
    }
}

NumeroSemestre menu_cli::demander_semestre()
{
    const std::string reponse {demander_texte("Semestre (1 ou 2) : ")};
    if (reponse == "1")
    {
        return NumeroSemestre::S1;
    }
    if (reponse == "2")
    {
        return NumeroSemestre::S2;
    }
    throw saisie_invalide{"semestre 1 ou 2 attendu"};
}

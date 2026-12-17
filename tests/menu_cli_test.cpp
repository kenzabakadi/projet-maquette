#include "doctest.h"
#include "menu_cli.h"
#include <filesystem>
#include <sstream>
#include <string>

namespace
{

// Lance le menu avec les réponses données (une par ligne) et renvoie tout ce qu'il a écrit.
// Les fichiers sont lus et écrits dans le dossier temporaire du système.
std::string sortie_du_menu(const std::string& reponses)
{
    const std::string dossier {std::filesystem::temp_directory_path().string() + "/"};
    std::istringstream entree {reponses};
    std::ostringstream sortie;
    menu_cli menu {entree, sortie, dossier, dossier};
    menu.executer();
    return sortie.str();
}

bool contient(const std::string& texte, const std::string& morceau)
{
    return texte.find(morceau) != std::string::npos;
}

// Réponses pour ajouter l'UE Stage (code vide, 7 ECTS, coefficient 6, aucune heure) au semestre 2.
const std::string ajouter_ue_stage {"3\n2\n\nUE Stage\n7\n6\n0\n0\n0\n0\n"};

} // namespace

TEST_CASE("[menu_cli] Choisir 0 quitte le menu")
{
    const std::string sortie {sortie_du_menu("0\n")};

    REQUIRE(contient(sortie, "=== Maquette : Maquette sans titre ==="));
    REQUIRE(contient(sortie, "Au revoir."));
}

TEST_CASE("[menu_cli] Un choix inconnu affiche un message et le menu continue")
{
    const std::string sortie {sortie_du_menu("9\n0\n")};

    REQUIRE(contient(sortie, "Choix invalide."));
    REQUIRE(contient(sortie, "Au revoir."));
}

TEST_CASE("[menu_cli] Le menu s'arrête proprement quand il n'y a plus rien à lire")
{
    const std::string sortie {sortie_du_menu("")};

    REQUIRE(contient(sortie, "Au revoir."));
}

TEST_CASE("[menu_cli] Une UE simple ajoutée apparaît à l'affichage dans le bon semestre")
{
    const std::string sortie {sortie_du_menu(ajouter_ue_stage + "2\n0\n")};

    REQUIRE(contient(sortie, "UE ajoutée."));
    REQUIRE(contient(sortie, "  Semestre : Semestre 2\n"
                             "    UE simple UE Stage : CI 0, CM 0, TD 0, TP 0, coefficient 6, 7 ECTS\n"));
}

TEST_CASE("[menu_cli] Une UE enlevée n'apparaît plus à l'affichage")
{
    const std::string sortie {sortie_du_menu(ajouter_ue_stage + "4\n2\nUE Stage\n2\n0\n")};

    REQUIRE(contient(sortie, "UE enlevée."));
    REQUIRE_FALSE(contient(sortie, "    UE simple UE Stage"));
}

TEST_CASE("[menu_cli] Enlever une UE inconnue affiche un message")
{
    const std::string sortie {sortie_du_menu("4\n1\nUE Fantôme\n0\n")};

    REQUIRE(contient(sortie, "Aucune UE de ce nom dans ce semestre."));
}

TEST_CASE("[menu_cli] Une saisie numérique invalide annule l'ajout et le menu continue")
{
    const std::string sortie {sortie_du_menu("3\n1\n\nUE Stage\nsept\n2\n0\n")};

    REQUIRE(contient(sortie, "Saisie invalide : entier positif attendu"));
    REQUIRE_FALSE(contient(sortie, "UE simple UE Stage"));
    REQUIRE(contient(sortie, "Au revoir."));
}

TEST_CASE("[menu_cli] Une maquette sauvegardée puis rechargée contient la même UE")
{
    sortie_du_menu(ajouter_ue_stage + "5\ntest_menu_cli.txt\n0\n");

    const std::string sortie {sortie_du_menu("1\ntest_menu_cli.txt\n2\n0\n")};

    REQUIRE(contient(sortie, "Maquette chargée."));
    REQUIRE(contient(sortie, "    UE simple UE Stage : CI 0, CM 0, TD 0, TP 0, coefficient 6, 7 ECTS\n"));
}

TEST_CASE("[menu_cli] Charger un fichier inexistant affiche un message et garde la maquette")
{
    const std::string sortie {sortie_du_menu("1\nfichier_qui_n_existe_pas.txt\n0\n")};

    REQUIRE(contient(sortie, "Impossible d'ouvrir le fichier fichier_qui_n_existe_pas.txt."));
    REQUIRE(contient(sortie, "Au revoir."));
}

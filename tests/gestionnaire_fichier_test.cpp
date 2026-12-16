#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "gestionnaire_fichier.h"
#include "maquette.h"
#include "ue_simple.h"
#include <fstream>
#include <memory>
#include <stdexcept>

TEST_CASE("La sauvegarde d'une maquette est valide")
{
    gestionnaire_fichier gf;
    maquette m {"Semestre 1", "Semestre 2"};
    m.ajouteUE(NumeroSemestre::S1, std::make_unique<ue_simple>(
        "INF6A", "UE Graphes", 5, 4, heures{0, 18, 20, 12}
    ));

    std::string nomFichier {"testSauvegardeMaquette.txt"};
    std::ofstream ofs {nomFichier};
    if (!ofs.is_open())
    {
        throw std::runtime_error("Fichier incorrect");
    }
    gf.sauvegardeMaquette(m, ofs);
    ofs.close();

    std::ifstream ifs {nomFichier};
    if (!ifs.is_open())
    {
        throw std::runtime_error("Fichier incorrect");
    }

    std::string maq;
    ifs >> maq;
    REQUIRE_EQ(maq, "Maquette");
}

TEST_CASE("Le chargement d'une maquette est valide")
{
    gestionnaire_fichier gf;
    maquette m {"Semestre 1", "Semestre 2"};
    m.ajouteUE(NumeroSemestre::S1, std::make_unique<ue_simple>(
        "INF6A", "UE Graphes", 5, 4, heures{0, 18, 20, 12}
    ));

    std::string nomFichier {"testChargementMaquette.txt"};
    std::ofstream ofs {nomFichier};
    if (!ofs.is_open())
    {
        throw std::runtime_error("Fichier incorrect");
    }
    gf.sauvegardeMaquette(m, ofs);
    ofs.close();

    std::ifstream ifs {nomFichier};
    if (!ifs.is_open())
    {
        throw std::runtime_error("Fichier incorrect");
    }

    maquette m2 {gf.chargeMaquette(ifs)};
    REQUIRE_EQ(m2.semestreNumero(NumeroSemestre::S1).intitule(),
                m.semestreNumero(NumeroSemestre::S1).intitule());

    REQUIRE_EQ(m2.semestreNumero(NumeroSemestre::S2).intitule(),
                m.semestreNumero(NumeroSemestre::S2).intitule());

    REQUIRE_EQ(m2.semestreNumero(NumeroSemestre::S1).nombre_ue(),
                m.semestreNumero(NumeroSemestre::S1).nombre_ue());

    REQUIRE_EQ(m2.semestreNumero(NumeroSemestre::S2).nombre_ue(),
                m.semestreNumero(NumeroSemestre::S2).nombre_ue());
}

TEST_CASE("Le chargement d'une maquette vide est valide")
{
    gestionnaire_fichier gf;
    maquette m {"Semestre 1", "Semestre 2"};

    std::string nomFichier {"testChargementMaquetteVide.txt"};
    std::ofstream ofs {nomFichier};
    if (!ofs.is_open())
    {
        throw std::runtime_error("Fichier incorrect");
    }
    gf.sauvegardeMaquette(m, ofs);
    ofs.close();

    std::ifstream ifs {nomFichier};
    if (!ifs.is_open())
    {
        throw std::runtime_error("Fichier incorrect");
    }

    maquette m2 {gf.chargeMaquette(ifs)};

    REQUIRE_EQ(m2.semestreNumero(NumeroSemestre::S1).nombre_ue(), 0);
    REQUIRE_EQ(m2.semestreNumero(NumeroSemestre::S2).nombre_ue(), 0);
}
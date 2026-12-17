#include "doctest.h"
#include "gestionnaire_fichier.h"
#include "maquette.h"
#include "ue_simple.h"
#include "ue_composee.h"
#include "ue_choix.h"
#include "ecue.h"
#include <sstream>
#include <fstream>
#include <memory>
#include <stdexcept>

TEST_CASE("La sauvegarde d'une maquette est valide")
{
    gestionnaire_fichier gf;
    maquette m {"Licence MIAGE", "Semestre 1", "Semestre 2"};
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
    maquette m {"Licence MIAGE", "Semestre 1", "Semestre 2"};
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
    maquette m {"Licence MIAGE", "Semestre 1", "Semestre 2"};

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

TEST_CASE("Une UE au code vide est relue à l'identique")
{
    maquette m {"Licence MIAGE", "Semestre 5", "Semestre 6"};
    m.ajouteUE(NumeroSemestre::S2, std::make_unique<ue_simple>("", "UE Stage", 7, 6, heures{}));
    std::stringstream flot;

    gestionnaire_fichier::sauvegardeMaquette(m, flot);
    maquette m2 {gestionnaire_fichier::chargeMaquette(flot)};

    REQUIRE_EQ(m2.intitule(), "Licence MIAGE");
    const ue& stage {m2.semestreNumero(NumeroSemestre::S2).ue_numero(0)};
    REQUIRE_EQ(stage.code(), "");
    REQUIRE_EQ(stage.intitule(), "UE Stage");
    REQUIRE_EQ(stage.ects(), 7);
}

TEST_CASE("Une UE composée contenant une UE à choix est sauvegardée puis relue avec les bonnes heures")
{
    maquette m {"Licence MIAGE", "Semestre 5", "Semestre 6"};
    auto communication {std::make_unique<ue_composee>("", "UE Communication", 4, 2.8)};
    communication->ajoute_element(std::make_unique<ecue>("Ecue Anglais", 1, heures{0, 0, 20, 0}));
    auto allemand {std::make_unique<ue_choix>("", "Allemand au choix", 0, 1)};
    allemand->ajoute_element(std::make_unique<ecue>("Ecue Allemand", 1, heures{0, 0, 20, 0}));
    allemand->ajoute_element(std::make_unique<ecue>("Ecue Allemand débutant", 1, heures{0, 0, 20, 0}));
    communication->ajoute_element(std::move(allemand));
    m.ajouteUE(NumeroSemestre::S2, std::move(communication));
    std::stringstream flot;

    gestionnaire_fichier::sauvegardeMaquette(m, flot);
    maquette m2 {gestionnaire_fichier::chargeMaquette(flot)};

    const ue& relue {m2.semestreNumero(NumeroSemestre::S2).ue_numero(0)};
    REQUIRE_EQ(relue.intitule(), "UE Communication");
    REQUIRE_EQ(relue.volume_horaire().td(), 40);
}

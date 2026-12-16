#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "maquette.h"

TEST_CASE("Une maquette est correctement construite")
{
    std::string intituleSemestre1 {"Semestre1"};
    std::string intituleSemestre2 {"Semestre2"};
    maquette m {intituleSemestre1, intituleSemestre2};
    SUBCASE("L'intitulé du premier semestre est correct")
    {
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S1).intitule(), intituleSemestre1);
    }
    SUBCASE("L'intitulé du second semestre est correct")
    {
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S2).intitule(), intituleSemestre2);
    }
}

TEST_CASE("Une UE est correctement ajoutée dans une maquette")
{
    maquette m {"Semestre1", "Semestre2"};

    SUBCASE("L'UE est correctement ajoutée au premier semestre")
    {
        auto ue1 {std::make_unique<ue>("INF6A", "UE Graphes", 5, 4)};
        m.ajouteUE(NumeroSemestre::S1, std::move(ue1));

        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S1).nombre_ue(), 1);
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S2).nombre_ue(), 0);
    }
    SUBCASE("L'UE est correctement ajoutée au second semestre")
    {
        auto ue1 {std::make_unique<ue>("INF6A", "UE Graphes", 5, 4)};
        m.ajouteUE(NumeroSemestre::S2, std::move(ue1));

        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S1).nombre_ue(), 0);
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S2).nombre_ue(), 1);
    }
}

TEST_CASE("Une UE est correctement enlevée d'une maquette")
{
    maquette m {"Semestre1", "Semestre2"};

    SUBCASE("L'UE est correctement enlevée du premier semestre")
    {
        std::string intituleUE {"UE Graphes"};
        auto ue1 {std::make_unique<ue>("INF6A", intituleUE, 5, 4)};
        m.ajouteUE(NumeroSemestre::S1, std::move(ue1));
        m.enleveUE(NumeroSemestre::S1, intituleUE);
        
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S1).nombre_ue(), 0);
    }
    SUBCASE("L'UE est correctement enlevée du second semestre")
    {
        std::string intituleUE {"UE Graphes"};
        auto ue1 {std::make_unique<ue>("INF6A", intituleUE, 5, 4)};
        m.ajouteUE(NumeroSemestre::S2, std::move(ue1));
        m.enleveUE(NumeroSemestre::S2, intituleUE);
        
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S2).nombre_ue(), 0);
    }
}

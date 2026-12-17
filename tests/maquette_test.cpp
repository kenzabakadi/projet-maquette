#include "doctest.h"
#include "maquette.h"
#include "ue_simple.h"
#include "afficheur.h"
#include <vector>

namespace
{

// Faux afficheur : note dans un journal les appels reçus, dans l'ordre.
class afficheur_factice_maquette : public afficheur
{
public:
    explicit afficheur_factice_maquette(std::vector<std::string>& journal) : d_journal{journal} {}

    void debut_maquette(const maquette&) override { d_journal.push_back("debut_maquette"); }
    void fin_maquette(const maquette&) override { d_journal.push_back("fin_maquette"); }
    void debut_semestre(const semestre& s) override { d_journal.push_back("debut " + s.intitule()); }
    void fin_semestre(const semestre& s) override { d_journal.push_back("fin " + s.intitule()); }
    void afficher_ue_simple(const ue_simple& u) override { d_journal.push_back(u.intitule()); }
    void debut_ue_composee(const ue_composee&) override {}
    void fin_ue_composee(const ue_composee&) override {}
    void debut_ue_choix(const ue_choix&) override {}
    void fin_ue_choix(const ue_choix&) override {}
    void afficher_ecue(const ecue&) override {}

private:
    std::vector<std::string>& d_journal;
};

} // namespace

TEST_CASE("Une maquette est correctement construite")
{
    std::string intituleSemestre1 {"Semestre1"};
    std::string intituleSemestre2 {"Semestre2"};
    maquette m {"Licence MIAGE", intituleSemestre1, intituleSemestre2};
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
    maquette m {"Licence MIAGE", "Semestre1", "Semestre2"};

    SUBCASE("L'UE est correctement ajoutée au premier semestre")
    {
        auto ue1 {std::make_unique<ue_simple>("INF6A", "UE Graphes", 5, 4, heures{})};
        m.ajouteUE(NumeroSemestre::S1, std::move(ue1));

        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S1).nombre_ue(), 1);
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S2).nombre_ue(), 0);
    }
    SUBCASE("L'UE est correctement ajoutée au second semestre")
    {
        auto ue1 {std::make_unique<ue_simple>("INF6A", "UE Graphes", 5, 4, heures{})};
        m.ajouteUE(NumeroSemestre::S2, std::move(ue1));

        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S1).nombre_ue(), 0);
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S2).nombre_ue(), 1);
    }
}

TEST_CASE("Une UE est correctement enlevée d'une maquette")
{
    maquette m {"Licence MIAGE", "Semestre1", "Semestre2"};

    SUBCASE("L'UE est correctement enlevée du premier semestre")
    {
        std::string intituleUE {"UE Graphes"};
        auto ue1 {std::make_unique<ue_simple>("INF6A", intituleUE, 5, 4, heures{})};
        m.ajouteUE(NumeroSemestre::S1, std::move(ue1));
        m.enleveUE(NumeroSemestre::S1, intituleUE);
        
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S1).nombre_ue(), 0);
    }
    SUBCASE("L'UE est correctement enlevée du second semestre")
    {
        std::string intituleUE {"UE Graphes"};
        auto ue1 {std::make_unique<ue_simple>("INF6A", intituleUE, 5, 4, heures{})};
        m.ajouteUE(NumeroSemestre::S2, std::move(ue1));
        m.enleveUE(NumeroSemestre::S2, intituleUE);
        
        REQUIRE_EQ(m.semestreNumero(NumeroSemestre::S2).nombre_ue(), 0);
    }
}

TEST_CASE("Une maquette a l'intitulé donné à sa création")
{
    maquette m {"Licence MIAGE", "Semestre1", "Semestre2"};
    REQUIRE_EQ(m.intitule(), "Licence MIAGE");
}

TEST_CASE("Afficher une maquette affiche ses deux semestres dans l'ordre entre début et fin")
{
    maquette m {"Licence MIAGE", "Semestre1", "Semestre2"};
    m.ajouteUE(NumeroSemestre::S2, std::make_unique<ue_simple>("", "UE Stage", 7, 6, heures{}));
    std::vector<std::string> journal;
    afficheur_factice_maquette a {journal};

    m.afficher(a);

    std::vector<std::string> attendu {"debut_maquette", "debut Semestre1", "fin Semestre1",
                                      "debut Semestre2", "UE Stage", "fin Semestre2", "fin_maquette"};
    REQUIRE(journal == attendu);
}

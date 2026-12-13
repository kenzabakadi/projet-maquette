#include "doctest.h"
#include "ue_choix.h"
#include <memory>
#include <vector>
#include <string>
#include "ecue.h"
#include "heures.h"
#include "afficheur.h"

void lesHeuresSont(const heures& h, int ci, int cm, int td, int tp)
{
    REQUIRE_EQ(h.ci(), ci);
    REQUIRE_EQ(h.cm(), cm);
    REQUIRE_EQ(h.td(), td);
    REQUIRE_EQ(h.tp(), tp);

}

class afficheur_factice : public afficheur {
public:
    afficheur_factice(std::vector<std::string>& journal) : d_journal{journal} {}

    void debut_maquette(const maquette&) override {}
    void fin_maquette(const maquette&) override {}

    void debut_semestre(const semestre&) override {}
    void fin_semestre(const semestre&) override {}

    void afficher_ue_simple(const ue_simple&) override {}

    void debut_ue_composee(const ue_composee&) override {}
    void fin_ue_composee(const ue_composee&) override {}

    void debut_ue_choix(const ue_choix&) override {
        d_journal.push_back("debut_ue_choix");
    }
    void fin_ue_choix(const ue_choix&) override {
        d_journal.push_back("fin_ue_choix");
    }

    void afficher_ecue(const ecue&) override {
        d_journal.push_back("ecue");
    }

private :
    std::vector<std::string>& d_journal;
};



TEST_CASE("[ue_choix] Une UE à choix garde l'intitulé donné à sa création")
{
    std::string intituleAttendu{"Allemand au choix"};
    ue_choix u {"", intituleAttendu, 3, 2};
    std::string intituleCalcule {u.intitule()};
    REQUIRE_EQ(intituleCalcule, intituleAttendu);
}

TEST_CASE("[ue_choix] Une UE à choix garde l'intitulé donné à sa création")
{
    std::string intituleAttendu{"Allemand au choix"};
    ue_choix u {"", intituleAttendu, 3, 2};
    std::string intituleCalcule {u.intitule()};
    REQUIRE_EQ(intituleCalcule, intituleAttendu);
}

TEST_CASE("[ue_choix] Une UE à choix neuve ne contient aucun élément")
{
    ue_choix u {"", "Allemand au choix", 3, 2};
    int nombreElementCalcule{u.nombre_elements()};
    int nombreElementAttendu{0};
    REQUIRE_EQ(nombreElementCalcule, nombreElementAttendu);
}


TEST_CASE("[ue_choix] Ajouter un élément augmente le nombre d'élément de un")
{
    ue_choix u {"", "Allemand au choix", 3, 2};
    int nombreElementAvant{u.nombre_elements()};
    u.ajoute_element(std::make_unique<ecue>("Ecue Allemand", 1, heures{0, 0, 20, 0}));
    int nombreElementCalcule{u.nombre_elements()};
    int nombreElementAttendu{nombreElementAvant + 1};
    REQUIRE_EQ(nombreElementCalcule, nombreElementAttendu);
}


TEST_CASE("[ue_choix] Sans élément, les heures valent 0")
{
    ue_choix u {"", "Allemand au choix", 3, 2};
    heures heuresCalculees{u.volume_horaire()};
    lesHeuresSont(heuresCalculees, 0, 0, 0, 0);
}


TEST_CASE("[ue_choix] Avec un seul élément, les heures de l'UE à choix sont celles de cet élément")
{
    ue_choix u {"", "Allemand au choix", 3, 2};
    u.ajoute_element(std::make_unique<ecue>("Ecue Allemand", 1, heures{2, 4, 20, 6}));
    heures heuresCalculees{u.volume_horaire()};
    lesHeuresSont(heuresCalculees, 2, 4, 20, 6);
}

TEST_CASE("[ue_choix] Avec 2 éléments, les heures sont le maximum de chaque catégorie")
{
    ue_choix u {"", "Allemand au choix", 3, 2};
    u.ajoute_element(std::make_unique<ecue>("Ecue Allemand", 1, heures{2, 4, 20, 6}));
    u.ajoute_element(std::make_unique<ecue>("Ecue Allemand débutant", 1, heures{0, 25, 10, 5}));
    heures heuresCalculees{u.volume_horaire()};
    lesHeuresSont(heuresCalculees, 2, 25, 20, 6);
}

TEST_CASE("[ue_choix] Le premier élément ajouté est à la position 0")
{
    ue_choix u {"", "Allemand au choix", 3, 2};
    std::string intituleAttendu {"Ecue Allemand"};
    u.ajoute_element(std::make_unique<ecue>(intituleAttendu, 1, heures{2, 4, 20, 6}));
    std::string intituleCalcule {u.element_numero(0).intitule()};
    REQUIRE_EQ(intituleCalcule, intituleAttendu );
}

TEST_CASE("[ue_choix] Afficher un ue_choix affiche ses ECUE entre debut et fin")
{
    std::vector<std::string> journal{};
    ue_choix u {"", "Allemand au choix", 3, 2};
    u.ajoute_element(std::make_unique<ecue>("Ecue Allemand", 1, heures{2, 4, 20, 6}));
    afficheur_factice a{journal};
    u.afficher(a);
    std::vector<std::string> appelsAttendus{"debut_ue_choix", "ecue", "fin_ue_choix"};
    REQUIRE(journal == appelsAttendus);
}
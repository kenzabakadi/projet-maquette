#include "doctest.h"
#include "ue_choix.h"
#include <memory>
#include <vector>
#include <string>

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
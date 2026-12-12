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
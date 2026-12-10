#include "doctest.h"
#include "ecue.h"

TEST_CASE("[ecue] Une ECUE restitue son intitulé et son coefficient")
{
    ecue algo{"Algorithmique", 1.5, heures{}};

    CHECK_EQ(algo.intitule(), "Algorithmique");
    CHECK_EQ(algo.coefficient(), doctest::Approx(1.5));
}

TEST_CASE("[ecue] Une ECUE a le volume horaire donné à sa création")
{
    ecue anglais{"Anglais", 1, heures{2, 10, 12, 8}};
    heures h = anglais.volume_horaire();

    REQUIRE_EQ(h.ci(), 2);
    REQUIRE_EQ(h.cm(), 10);
    REQUIRE_EQ(h.td(), 12);
    REQUIRE_EQ(h.tp(), 8);
}

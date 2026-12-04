#include "doctest.h"
#include "heures.h"

TEST_CASE("[heures] Des heures créées sans valeur valent 0 en CI, CM, TD et TP")
{
    heures h;
    REQUIRE_EQ(h.ci(), 0);
    REQUIRE_EQ(h.cm(), 0);
    REQUIRE_EQ(h.td(), 0);
    REQUIRE_EQ(h.tp(), 0);
}

TEST_CASE("[heures] Des heures créées avec des valeurs renvoient ces valeurs en CI, CM, TD et TP")
{
    heures h{1, 10, 20, 8};
    REQUIRE_EQ(h.ci(), 1);
    REQUIRE_EQ(h.cm(), 10);
    REQUIRE_EQ(h.td(), 20);
    REQUIRE_EQ(h.tp(), 8);
}

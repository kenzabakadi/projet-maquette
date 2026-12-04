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

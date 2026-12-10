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

TEST_CASE("[heures] La somme de deux heures additionne chaque type d'heures séparément")
{
    heures h1{1, 10, 20, 8};
    heures h2{2, 5, 3, 4};
    heures somme = h1 + h2;
    REQUIRE_EQ(somme.ci(), 3);
    REQUIRE_EQ(somme.cm(), 15);
    REQUIRE_EQ(somme.td(), 23);
    REQUIRE_EQ(somme.tp(), 12);
}

TEST_CASE("[heures] Le maximum de deux heures prend le maximum de chaque type d'heures séparément")
{
    heures h1{1, 10, 20, 8};
    heures h2{2, 5, 30, 4};
    heures maximum = h1.maximum(h2);
    REQUIRE_EQ(maximum.ci(), 2);
    REQUIRE_EQ(maximum.cm(), 10);
    REQUIRE_EQ(maximum.td(), 30);
    REQUIRE_EQ(maximum.tp(), 8);
}

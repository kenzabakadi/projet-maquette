#include "doctest.h"
#include "ecue.h"

TEST_CASE("[ecue] Une ECUE restitue son intitulé et son coefficient")
{
    ecue algo{"Algorithmique", 1.5};

    CHECK_EQ(algo.intitule(), "Algorithmique");
    CHECK_EQ(algo.coefficient(), doctest::Approx(1.5));
}
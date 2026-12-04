#include "doctest.h"
#include "ue_simple.h"

TEST_CASE("[ue_simple] Une UE simple restitue son code, son intitulé, ses crédits et son coefficient")
{
    ue_simple projet{"INF5P", "Projet tutoré", 6, 2.0};

    CHECK_EQ(projet.code(), "INF5P");
    CHECK_EQ(projet.intitule(), "Projet tutoré");
    CHECK_EQ(projet.credits(), 6);
    CHECK_EQ(projet.coefficient(), doctest::Approx(2.0));
}
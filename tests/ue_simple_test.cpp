#include "doctest.h"
#include "ue_simple.h"

TEST_CASE("[ue_simple] Une UE simple restitue son code, son intitulé, ses crédits et son coefficient")
{
    ue_simple projet{"INF5P", "Projet tutoré", 6, 2.0, heures{}};

    CHECK_EQ(projet.code(), "INF5P");
    CHECK_EQ(projet.intitule(), "Projet tutoré");
    CHECK_EQ(projet.ects(), 6);
    CHECK_EQ(projet.coefficient(), doctest::Approx(2.0));
}

TEST_CASE("[ue_simple] Une UE simple a le volume horaire donné à sa création")
{
    ue_simple graphes{"INF6A", "Graphes", 5, 4, heures{0, 18, 20, 12}};
    heures h = graphes.volume_horaire();

    REQUIRE_EQ(h.ci(), 0);
    REQUIRE_EQ(h.cm(), 18);
    REQUIRE_EQ(h.td(), 20);
    REQUIRE_EQ(h.tp(), 12);
}

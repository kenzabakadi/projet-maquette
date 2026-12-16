#include "doctest.h"
#include "ue_simple.h"
#include "afficheur.h"
#include <string>

// Espion : retient le code de l'UE simple qu'on lui demande d'afficher.
class afficheur_espion_ue_simple : public afficheur
{
public:
    std::string ue_affichee;

    void debut_maquette(const maquette&) override {}
    void fin_maquette(const maquette&) override {}
    void debut_semestre(const semestre&) override {}
    void fin_semestre(const semestre&) override {}
    void debut_ue_composee(const ue_composee&) override {}
    void fin_ue_composee(const ue_composee&) override {}
    void debut_ue_choix(const ue_choix&) override {}
    void fin_ue_choix(const ue_choix&) override {}
    void afficher_ecue(const ecue&) override {}

    void afficher_ue_simple(const ue_simple& u) override
    {
        ue_affichee = u.code();
    }
};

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

TEST_CASE("[ue_simple] Une UE simple se fait afficher par l'afficheur comme une UE simple")
{
    ue_simple projet{"INF5P", "Projet tutoré", 6, 2.0, heures{}};
    afficheur_espion_ue_simple a;

    projet.afficher(a);

    REQUIRE_EQ(a.ue_affichee, "INF5P");
}

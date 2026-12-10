#include "doctest.h"
#include "ecue.h"
#include "afficheur.h"
#include <string>

// Espion : retient l'intitulé de l'ECUE qu'on lui demande d'afficher.
class afficheur_espion_ecue : public afficheur
{
public:
    std::string ecue_affichee;

    void debut_maquette(const maquette&) override {}
    void fin_maquette(const maquette&) override {}
    void debut_semestre(const semestre&) override {}
    void fin_semestre(const semestre&) override {}
    void afficher_ue_simple(const ue_simple&) override {}
    void debut_ue_composee(const ue_composee&) override {}
    void fin_ue_composee(const ue_composee&) override {}
    void debut_ue_choix(const ue_choix&) override {}
    void fin_ue_choix(const ue_choix&) override {}

    void afficher_ecue(const ecue& e) override
    {
        ecue_affichee = e.intitule();
    }
};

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

TEST_CASE("[ecue] Une ECUE se fait afficher par l'afficheur comme une ECUE")
{
    ecue allemand{"Allemand", 1, heures{0, 0, 20, 0}};
    afficheur_espion_ecue a;

    allemand.afficher(a);

    REQUIRE_EQ(a.ecue_affichee, "Allemand");
}

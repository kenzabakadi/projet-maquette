#include "doctest.h"
#include "ue_composee.h"
#include "afficheur.h"
#include <memory>
#include <string>
#include <vector>

namespace
{

// Espion : note dans l'ordre les appels reçus pendant l'affichage.
class afficheur_espion_composee : public afficheur
{
public:
    std::vector<std::string> appels;

    void debut_maquette(const maquette&) override {}
    void fin_maquette(const maquette&) override {}
    void debut_semestre(const semestre&) override {}
    void fin_semestre(const semestre&) override {}
    void afficher_ue_simple(const ue_simple&) override {}
    void debut_ue_choix(const ue_choix&) override {}
    void fin_ue_choix(const ue_choix&) override {}
    void afficher_ecue(const ecue&) override {}

    void debut_ue_composee(const ue_composee& u) override
    {
        appels.push_back("debut " + u.code());
    }

    void fin_ue_composee(const ue_composee& u) override
    {
        appels.push_back("fin " + u.code());
    }
};

// Manchon de test : un élément quelconque (ECUE, UE à choix...) avec
// l'implémentation la plus simple possible, pour ne pas dépendre des autres classes.
class element_manchon_composee : public element
{
public:
    element_manchon_composee(const std::string& intitule, const heures& h) :
        element{intitule, 1}, d_heures{h}
    {
    }

    heures volume_horaire() const override
    {
        return d_heures;
    }

    // Un élément affiché se note lui-même dans l'espion.
    void afficher(afficheur& a) const override
    {
        if (auto espion = dynamic_cast<afficheur_espion_composee*>(&a))
        {
            espion->appels.push_back(intitule());
        }
    }

private:
    heures d_heures;
};

} // namespace

TEST_CASE("[ue_composee] Une UE composée est vide à sa création")
{
    ue_composee communication{"INF5C", "Communication", 3, 2};

    CHECK_EQ(communication.code(), "INF5C");
    CHECK_EQ(communication.ects(), 3);
    CHECK_EQ(communication.nombre_elements(), 0);
}

TEST_CASE("[ue_composee] Une UE composée contient les éléments qu'on lui ajoute, dans l'ordre")
{
    ue_composee communication{"INF5C", "Communication", 3, 2};

    communication.ajoute_element(std::make_unique<element_manchon_composee>("Anglais", heures{}));
    communication.ajoute_element(std::make_unique<element_manchon_composee>("Choix allemand", heures{}));

    REQUIRE_EQ(communication.nombre_elements(), 2);
    CHECK_EQ(communication.element_numero(0).intitule(), "Anglais");
    CHECK_EQ(communication.element_numero(1).intitule(), "Choix allemand");
}

TEST_CASE("[ue_composee] Le volume horaire d'une UE composée est la somme de celui de ses éléments")
{
    ue_composee communication{"INF5C", "Communication", 3, 2};
    communication.ajoute_element(std::make_unique<element_manchon_composee>("Anglais", heures{1, 10, 12, 0}));
    communication.ajoute_element(std::make_unique<element_manchon_composee>("Choix allemand", heures{0, 4, 20, 6}));

    heures h = communication.volume_horaire();

    REQUIRE_EQ(h.ci(), 1);
    REQUIRE_EQ(h.cm(), 14);
    REQUIRE_EQ(h.td(), 32);
    REQUIRE_EQ(h.tp(), 6);
}

TEST_CASE("[ue_composee] Une UE composée s'affiche en encadrant l'affichage de ses éléments")
{
    ue_composee communication{"INF5C", "Communication", 3, 2};
    communication.ajoute_element(std::make_unique<element_manchon_composee>("Anglais", heures{}));
    communication.ajoute_element(std::make_unique<element_manchon_composee>("Choix allemand", heures{}));
    afficheur_espion_composee a;

    communication.afficher(a);

    std::vector<std::string> attendu{"debut INF5C", "Anglais", "Choix allemand", "fin INF5C"};
    REQUIRE_EQ(a.appels, attendu);
}

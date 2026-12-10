#include "doctest.h"
#include "ue_composee.h"
#include <memory>
#include <string>

// Manchon de test : un élément quelconque (ECUE, UE à choix...) avec
// l'implémentation la plus simple possible, pour ne pas dépendre des autres classes.
class element_manchon : public element
{
public:
    element_manchon(const std::string& intitule, const heures& h) :
        element{intitule, 1}, d_heures{h}
    {
    }

    heures volume_horaire() const override
    {
        return d_heures;
    }

    void afficher(afficheur&) const override
    {
    }

private:
    heures d_heures;
};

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

    communication.ajoute_element(std::make_unique<element_manchon>("Anglais", heures{}));
    communication.ajoute_element(std::make_unique<element_manchon>("Choix allemand", heures{}));

    REQUIRE_EQ(communication.nombre_elements(), 2);
    CHECK_EQ(communication.element_numero(0).intitule(), "Anglais");
    CHECK_EQ(communication.element_numero(1).intitule(), "Choix allemand");
}

#include "doctest.h"
#include "element.h"
#include <string>

// Manchon de test : element est abstraite, on la dérive avec
// l'implémentation la plus simple possible pour pouvoir la tester.
class element_manchon : public element
{
public:
    element_manchon(const std::string& intitule, double coefficient) :
        element{intitule, coefficient}
    {
    }

    heures volume_horaire() const override
    {
        return heures{};
    }
};

TEST_CASE("[element] Un élément a l'intitulé donné à sa création")
{
    element_manchon e{"Ecue Java", 2.5};
    REQUIRE_EQ(e.intitule(), "Ecue Java");
}

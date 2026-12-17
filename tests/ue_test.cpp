#include "doctest.h"
#include "ue.h"
#include <string>

namespace
{

// Manchon de test : ue est abstraite, on la dérive avec
// l'implémentation la plus simple possible pour pouvoir la tester.
class ue_manchon : public ue
{
public:
    ue_manchon(const std::string& code, const std::string& intitule, int ects, double coefficient) :
        ue{code, intitule, ects, coefficient}
    {
    }

    heures volume_horaire() const override
    {
        return heures{};
    }

    void afficher(afficheur&) const override
    {
    }
};

} // namespace

TEST_CASE("[ue] Une UE a le code donné à sa création")
{
    ue_manchon u{"INF6A", "UE Graphes", 5, 4};
    REQUIRE_EQ(u.code(), "INF6A");
}

TEST_CASE("[ue] Une UE a le nombre de crédits ECTS donné à sa création")
{
    ue_manchon u{"INF6B", "UE Développement internet", 8, 10};
    REQUIRE_EQ(u.ects(), 8);
}

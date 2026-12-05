#include "doctest.h"
#include "semestre.h"
#include "ue.h"

#include <string>

class ue_manchon_semestre : public ue
{
public:
    ue_manchon_semestre(const std::string& code, const std::string& intitule, int ects, double coefficient) :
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



TEST_CASE("Un semestre créé avec un intitulé renvoie cet intitulé") {
    std::string intituleAttendu {"semestre 6"};
    semestre s {intituleAttendu};
    std::string intituleCalcule{s.intitule()};
    REQUIRE_EQ(intituleCalcule, intituleAttendu);
}

TEST_CASE("Un semestre neuf ne contient aucune UE") {
    std::string intituleAttendu {"semestre 6"};
    semestre s {intituleAttendu};
    int nombreUeCalcule{s.nombre_ue()};
    int nombreUeAttendu{0};
    REQUIRE_EQ(nombreUeCalcule, nombreUeAttendu);

}
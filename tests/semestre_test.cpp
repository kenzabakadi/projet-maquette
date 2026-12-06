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

TEST_CASE("Ajouter une UE à un semestre augmente le nombre d'UE de un") {
    semestre s {"semestre 6"};
    int nombreUeAvant {s.nombre_ue()};
    s.ajoute_ue(std::make_unique<ue_manchon_semestre>("", "UE STAGE", 7, 6));
    int nombreUeCalcule{s.nombre_ue()};
    int nombreUeAttendu{nombreUeAvant+1};
    REQUIRE_EQ(nombreUeCalcule, nombreUeAttendu);
}

TEST_CASE("Enlever une UE d'un semestre diminue le nombre d'UE de un") {
     semestre s {"semestre 6"};
    s.ajoute_ue(std::make_unique<ue_manchon_semestre>("", "UE STAGE", 7, 6));
    int nombreUeAvant {s.nombre_ue()};
    s.enleve_ue("UE STAGE");
    int nombreUeCalcule{s.nombre_ue()};
    int nombreUeAttendu{nombreUeAvant-1};
    REQUIRE_EQ(nombreUeCalcule, nombreUeAttendu);
}

TEST_CASE("La premiere UE ajoutée est à la position 0") {
    semestre s {"semestre 6"};
    std::string intituleAttendu {"UE Stage"};
    s.ajoute_ue(std::make_unique<ue_manchon_semestre>("",intituleAttendu, 7, 6));
    std::string intituleCalcule{s.ue_numero(0).intitule()};
    REQUIRE_EQ(intituleCalcule, intituleAttendu);
}


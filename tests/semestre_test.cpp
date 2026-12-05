#include "doctest.h"
#include "semestre.h"

#include <string>

TEST_CASE("Un semestre créé avec un intitulé renvoie cet intitulé") {
    std::string intituleAttendu {"semestre 6"};
    semestre s {intituleAttendu};
    std::string intituleCalcule{s.intitule()};
    REQUIRE_EQ(intituleCalcule, intituleAttendu);
}
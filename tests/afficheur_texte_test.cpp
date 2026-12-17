#include "doctest.h"
#include "afficheur_texte.h"
#include "ecue.h"
#include "maquette.h"
#include "semestre.h"
#include "ue_choix.h"
#include "ue_composee.h"
#include "ue_simple.h"
#include <memory>
#include <sstream>
#include <string>

namespace
{

std::unique_ptr<ue_composee> ue_communication()
{
    auto communication {std::make_unique<ue_composee>("", "UE Communication", 4, 2.8)};
    communication->ajoute_element(std::make_unique<ecue>("Ecue Anglais", 1, heures{0, 0, 20, 0}));
    auto allemand {std::make_unique<ue_choix>("", "Allemand au choix", 0, 1)};
    allemand->ajoute_element(std::make_unique<ecue>("Ecue Allemand", 1, heures{0, 0, 20, 0}));
    allemand->ajoute_element(std::make_unique<ecue>("Ecue Allemand débutant", 1, heures{0, 0, 20, 0}));
    communication->ajoute_element(std::move(allemand));
    return communication;
}

} // namespace

TEST_CASE("[afficheur_texte] Une ECUE s'affiche sur une ligne avec ses heures et son coefficient")
{
    std::ostringstream sortie;
    afficheur_texte a {sortie};
    ecue java {"Ecue Java", 1.5, heures{0, 10, 0, 10}};

    java.afficher(a);

    REQUIRE_EQ(sortie.str(), "ECUE Ecue Java : CI 0, CM 10, TD 0, TP 10, coefficient 1.5\n");
}

TEST_CASE("[afficheur_texte] Une UE simple sans code s'affiche avec son intitulé, ses heures, son coefficient et ses ECTS")
{
    std::ostringstream sortie;
    afficheur_texte a {sortie};
    ue_simple stage {"", "UE Stage", 7, 6, heures{}};

    stage.afficher(a);

    REQUIRE_EQ(sortie.str(), "UE simple UE Stage : CI 0, CM 0, TD 0, TP 0, coefficient 6, 7 ECTS\n");
}

TEST_CASE("[afficheur_texte] Le code d'une UE s'affiche devant son intitulé quand il existe")
{
    std::ostringstream sortie;
    afficheur_texte a {sortie};
    ue_simple graphes {"INF6A", "UE Graphes", 5, 4, heures{0, 12, 20, 0}};

    graphes.afficher(a);

    REQUIRE_EQ(sortie.str(), "UE simple INF6A UE Graphes : CI 0, CM 12, TD 20, TP 0, coefficient 4, 5 ECTS\n");
}

TEST_CASE("[afficheur_texte] Une UE composée contenant un choix s'affiche avec ses éléments indentés en dessous")
{
    std::ostringstream sortie;
    afficheur_texte a {sortie};

    ue_communication()->afficher(a);

    REQUIRE_EQ(sortie.str(),
               "UE composée UE Communication : CI 0, CM 0, TD 40, TP 0, coefficient 2.8, 4 ECTS\n"
               "  ECUE Ecue Anglais : CI 0, CM 0, TD 20, TP 0, coefficient 1\n"
               "  UE à choix Allemand au choix : CI 0, CM 0, TD 20, TP 0, coefficient 1, 0 ECTS\n"
               "    ECUE Ecue Allemand : CI 0, CM 0, TD 20, TP 0, coefficient 1\n"
               "    ECUE Ecue Allemand débutant : CI 0, CM 0, TD 20, TP 0, coefficient 1\n");
}

TEST_CASE("[afficheur_texte] Un semestre affiche ses UE puis le total de ses heures et de ses ECTS")
{
    std::ostringstream sortie;
    afficheur_texte a {sortie};
    semestre s6 {"Semestre 6"};
    s6.ajoute_ue(std::make_unique<ue_simple>("", "UE Stage", 7, 6, heures{}));
    s6.ajoute_ue(ue_communication());

    s6.afficher(a);

    std::string texte {sortie.str()};
    REQUIRE_EQ(texte.substr(0, texte.find('\n')), "Semestre : Semestre 6");
    REQUIRE_NE(texte.find("  UE simple UE Stage"), std::string::npos);
    REQUIRE_NE(texte.find("    ECUE Ecue Anglais"), std::string::npos);
    REQUIRE_NE(texte.find("  Total Semestre 6 : CI 0, CM 0, TD 40, TP 0, 11 ECTS\n"), std::string::npos);
}

TEST_CASE("[afficheur_texte] Une maquette affiche son intitulé puis ses deux semestres indentés")
{
    std::ostringstream sortie;
    afficheur_texte a {sortie};
    maquette m {"Licence MIAGE", "Semestre 5", "Semestre 6"};

    m.afficher(a);

    REQUIRE_EQ(sortie.str(),
               "Maquette : Licence MIAGE\n"
               "  Semestre : Semestre 5\n"
               "    Total Semestre 5 : CI 0, CM 0, TD 0, TP 0, 0 ECTS\n"
               "  Semestre : Semestre 6\n"
               "    Total Semestre 6 : CI 0, CM 0, TD 0, TP 0, 0 ECTS\n");
}

#include "doctest.h"
#include "afficheur_texte.h"
#include "gestionnaire_fichier.h"
#include "maquette.h"
#include "semestre.h"
#include "ue.h"
#include <fstream>
#include <sstream>
#include <string>

// Test d'acceptation : le semestre 6 de l'énoncé, chargé depuis data/maquette_s6.txt,
// doit donner exactement les totaux du tableau de l'énoncé.

namespace
{

maquette maquette_de_l_enonce()
{
    std::ifstream fichier {std::string{DOSSIER_PROJET} + "/data/maquette_s6.txt"};
    REQUIRE(fichier.is_open());
    return gestionnaire_fichier::chargeMaquette(fichier);
}

} // namespace

TEST_CASE("[acceptation] Le semestre 6 de l'énoncé a 104 h de CM, 92 h de TD, 36 h de TP et 32 ECTS")
{
    const maquette m {maquette_de_l_enonce()};
    const semestre& s6 {m.semestreNumero(NumeroSemestre::S2)};

    heures total;
    int ects {0};
    for (int i {0}; i < s6.nombre_ue(); ++i)
    {
        total = total + s6.ue_numero(i).volume_horaire();
        ects += s6.ue_numero(i).ects();
    }

    REQUIRE_EQ(m.intitule(), "Licence Informatique Parcours MIAGE");
    REQUIRE_EQ(s6.nombre_ue(), 5);
    REQUIRE_EQ(total.cm(), 104);
    REQUIRE_EQ(total.td(), 92);
    REQUIRE_EQ(total.tp(), 36);
    REQUIRE_EQ(ects, 32);
}

TEST_CASE("[acceptation] Les heures de chaque UE du semestre 6 sont celles de l'énoncé")
{
    const maquette m {maquette_de_l_enonce()};
    const semestre& s6 {m.semestreNumero(NumeroSemestre::S2)};

    const heures developpement {s6.ue_numero(0).volume_horaire()};
    REQUIRE_EQ(developpement.cm(), 31);
    REQUIRE_EQ(developpement.td(), 17);
    REQUIRE_EQ(developpement.tp(), 36);

    const heures gestion {s6.ue_numero(2).volume_horaire()};
    REQUIRE_EQ(gestion.cm(), 61);
    REQUIRE_EQ(gestion.td(), 15);

    // UE Communication : Anglais (20 h de TD) + le maximum du choix d'allemand (20 h de TD)
    const heures communication {s6.ue_numero(4).volume_horaire()};
    REQUIRE_EQ(communication.td(), 40);
}

TEST_CASE("[acceptation] L'affichage texte du semestre 6 se termine par les totaux de l'énoncé")
{
    const maquette m {maquette_de_l_enonce()};
    std::ostringstream sortie;
    afficheur_texte a {sortie};

    m.afficher(a);

    REQUIRE_NE(sortie.str().find("Total Semestre 6 : CI 0, CM 104, TD 92, TP 36, 32 ECTS"), std::string::npos);
}

TEST_CASE("[acceptation] Le semestre 6 sauvegardé puis rechargé donne les mêmes totaux")
{
    const maquette m {maquette_de_l_enonce()};
    std::stringstream flot;

    gestionnaire_fichier::sauvegardeMaquette(m, flot);
    const maquette relue {gestionnaire_fichier::chargeMaquette(flot)};

    std::ostringstream avant;
    std::ostringstream apres;
    afficheur_texte a1 {avant};
    afficheur_texte a2 {apres};
    m.afficher(a1);
    relue.afficher(a2);
    REQUIRE_EQ(apres.str(), avant.str());
}

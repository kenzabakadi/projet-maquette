#include "doctest.h"
#include "semestre.h"
#include "ue.h"
#include "afficheur.h"


#include <string>
#include <vector>

namespace
{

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

class afficheur_factice : public afficheur {
public:
    void debut_semestre(const semestre&) override {
        d_journal.push_back("debut_semestre");
    }
    void fin_semestre(const semestre&) override {
        d_journal.push_back("fin_semestre");
    }
    afficheur_factice(std::vector<std::string>& journal) : d_journal{journal} {}
    void debut_maquette(const maquette&) override {}
    void fin_maquette(const maquette&) override {}


    void afficher_ue_simple(const ue_simple&) override {}

    void debut_ue_composee(const ue_composee&) override {}
    void fin_ue_composee(const ue_composee&) override {}

    void debut_ue_choix(const ue_choix&) override {}
    void fin_ue_choix(const ue_choix&) override {}

    void afficher_ecue(const ecue&) override {}


private :
    std::vector<std::string>& d_journal;

};

class ue_manchon_affichage : public ue {
public:
    ue_manchon_affichage(const std::string& intitule, std::vector<std::string>& journal) :
        ue{"", intitule, 6, 2.0}, d_journal{journal}
    {}
    heures volume_horaire() const override {
        return heures{};
    }
    void afficher (afficheur&) const override {
        d_journal.push_back("ue");
    }

private :
    std::vector<std::string>& d_journal;
};

} // namespace


TEST_CASE("[semestre] Un semestre créé avec un intitulé renvoie cet intitulé") {
    std::string intituleAttendu {"semestre 6"};
    semestre s {intituleAttendu};
    std::string intituleCalcule{s.intitule()};
    REQUIRE_EQ(intituleCalcule, intituleAttendu);
}

TEST_CASE("[semestre] Un semestre neuf ne contient aucune UE") {
    std::string intituleAttendu {"semestre 6"};
    semestre s {intituleAttendu};
    int nombreUeCalcule{s.nombre_ue()};
    int nombreUeAttendu{0};
    REQUIRE_EQ(nombreUeCalcule, nombreUeAttendu);
}

TEST_CASE("[semestre] Ajouter une UE à un semestre augmente le nombre d'UE de un") {
    semestre s {"semestre 6"};
    int nombreUeAvant {s.nombre_ue()};
    s.ajoute_ue(std::make_unique<ue_manchon_semestre>("", "UE STAGE", 7, 6));
    int nombreUeCalcule{s.nombre_ue()};
    int nombreUeAttendu{nombreUeAvant+1};
    REQUIRE_EQ(nombreUeCalcule, nombreUeAttendu);
}

TEST_CASE("[semestre] Enlever une UE d'un semestre diminue le nombre d'UE de un") {
     semestre s {"semestre 6"};
    s.ajoute_ue(std::make_unique<ue_manchon_semestre>("", "UE STAGE", 7, 6));
    int nombreUeAvant {s.nombre_ue()};
    s.enleve_ue("UE STAGE");
    int nombreUeCalcule{s.nombre_ue()};
    int nombreUeAttendu{nombreUeAvant-1};
    REQUIRE_EQ(nombreUeCalcule, nombreUeAttendu);
}

TEST_CASE("[semestre] La première UE ajoutée est à la position 0") {
    semestre s {"semestre 6"};
    std::string intituleAttendu {"UE Stage"};
    s.ajoute_ue(std::make_unique<ue_manchon_semestre>("",intituleAttendu, 7, 6));
    std::string intituleCalcule{s.ue_numero(0).intitule()};
    REQUIRE_EQ(intituleCalcule, intituleAttendu);
}

TEST_CASE("[semestre] Afficher un semestre vide appelle debut_semestre puis fin_semestre") {
    semestre s {"semestre 6"};
    std::vector<std::string> journal{};
    afficheur_factice a{journal};
    s.afficher(a);
    std::vector<std::string> appelsAttendus {"debut_semestre", "fin_semestre"};
    REQUIRE(journal == appelsAttendus);
}

TEST_CASE("[semestre] Enlever une UE enlève la bonne UE") {
    semestre s {"semestre 6"};
    s.ajoute_ue(std::make_unique<ue_manchon_semestre>("","UE A", 6, 2));
    s.ajoute_ue(std::make_unique<ue_manchon_semestre>("","UE B", 6, 2));
    s.enleve_ue("UE A");
    std::string intituleCalcule{s.ue_numero(0).intitule()};
    std::string intituleAttendu {"UE B"};
    REQUIRE_EQ(intituleCalcule, intituleAttendu);
}

TEST_CASE("[semestre] Afficher un semestre affiche ses UE entre debut et fin"){
    std::vector<std::string> journal{};
    semestre s{"semestre 6"};
    s.ajoute_ue(std::make_unique<ue_manchon_affichage>("UE Stage", journal));
    afficheur_factice a{journal};
    s.afficher(a);
    std::vector<std::string>appelsAttendus{"debut_semestre", "ue", "fin_semestre"};
    REQUIRE(journal == appelsAttendus);
}

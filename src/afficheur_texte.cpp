//
// Created by Kenza B on 01/12/2026.
//

#include "afficheur_texte.h"
#include "ecue.h"
#include "heures.h"
#include "maquette.h"
#include "semestre.h"
#include "ue.h"
#include "ue_choix.h"
#include "ue_composee.h"
#include "ue_simple.h"
#include <sstream>

namespace
{

std::string texte_heures(const heures& h)
{
    std::ostringstream texte;
    texte << "CI " << h.ci() << ", CM " << h.cm() << ", TD " << h.td() << ", TP " << h.tp();
    return texte.str();
}

std::string texte_coefficient(double coefficient)
{
    std::ostringstream texte;
    texte << "coefficient " << coefficient;
    return texte.str();
}

// "code intitulé", ou seulement l'intitulé quand le code est vide.
std::string nom_ue(const ue& u)
{
    return u.code().empty() ? u.intitule() : u.code() + " " + u.intitule();
}

// Ligne commune aux trois sortes d'UE : nom, heures, coefficient et ECTS.
std::string texte_ue(const std::string& sorte, const ue& u)
{
    return sorte + " " + nom_ue(u) + " : " + texte_heures(u.volume_horaire()) + ", "
           + texte_coefficient(u.coefficient()) + ", " + std::to_string(u.ects()) + " ECTS";
}

} // namespace

afficheur_texte::afficheur_texte(std::ostream& os) : d_os{os}, d_niveau{0}
{
}

void afficheur_texte::ecrire_ligne(const std::string& texte)
{
    d_os << std::string(2 * d_niveau, ' ') << texte << '\n';
}

void afficheur_texte::debut_maquette(const maquette& m)
{
    ecrire_ligne("Maquette : " + m.intitule());
    ++d_niveau;
}

void afficheur_texte::fin_maquette(const maquette&)
{
    --d_niveau;
}

void afficheur_texte::debut_semestre(const semestre& s)
{
    ecrire_ligne("Semestre : " + s.intitule());
    ++d_niveau;
}

void afficheur_texte::fin_semestre(const semestre& s)
{
    heures total;
    int ects {0};
    for (int i {0}; i < s.nombre_ue(); ++i)
    {
        total = total + s.ue_numero(i).volume_horaire();
        ects += s.ue_numero(i).ects();
    }
    ecrire_ligne("Total " + s.intitule() + " : " + texte_heures(total) + ", " + std::to_string(ects) + " ECTS");
    --d_niveau;
}

void afficheur_texte::afficher_ue_simple(const ue_simple& u)
{
    ecrire_ligne(texte_ue("UE simple", u));
}

void afficheur_texte::debut_ue_composee(const ue_composee& u)
{
    ecrire_ligne(texte_ue("UE composée", u));
    ++d_niveau;
}

void afficheur_texte::fin_ue_composee(const ue_composee&)
{
    --d_niveau;
}

void afficheur_texte::debut_ue_choix(const ue_choix& u)
{
    ecrire_ligne(texte_ue("UE à choix", u));
    ++d_niveau;
}

void afficheur_texte::fin_ue_choix(const ue_choix&)
{
    --d_niveau;
}

void afficheur_texte::afficher_ecue(const ecue& e)
{
    ecrire_ligne("ECUE " + e.intitule() + " : " + texte_heures(e.volume_horaire()) + ", "
                 + texte_coefficient(e.coefficient()));
}

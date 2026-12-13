//
// Created by Kenza B on 01/12/2026.
//

#include "ue_choix.h"
#include "afficheur.h"

ue_choix::ue_choix (const std::string& code, const std::string& intitule, int ects, double coefficient) :
    ue{code, intitule, ects, coefficient}
{}

void ue_choix::afficher(afficheur& a) const
{
    a.debut_ue_choix(*this);
    for (const auto& e : d_elements)
    {
        e->afficher(a);
    }
    a.fin_ue_choix(*this);
}

int ue_choix::nombre_elements() const
{
    return d_elements.size();
}
void ue_choix::ajoute_element(std::unique_ptr<element> e)
{
    d_elements.push_back(std::move(e));
}

heures ue_choix::volume_horaire() const
{
    heures resultat {};
    for (const auto& e : d_elements)
    {
        resultat = resultat.maximum(e->volume_horaire());
    }

    return resultat;
}

const element& ue_choix::element_numero(int position) const
{
    return *d_elements[position];
}
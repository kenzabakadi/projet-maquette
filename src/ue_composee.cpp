//
// Created by Kenza B on 01/12/2026.
//

#include "ue_composee.h"
#include "afficheur.h"

ue_composee::ue_composee(const std::string& code, const std::string& intitule, int ects, double coefficient) :
    ue{code, intitule, ects, coefficient}
{
}

int ue_composee::nombre_elements() const
{
    return static_cast<int>(d_elements.size());
}

void ue_composee::ajoute_element(std::unique_ptr<element> e)
{
    d_elements.push_back(std::move(e));
}

const element& ue_composee::element_numero(int position) const
{
    return *d_elements[position];
}

heures ue_composee::volume_horaire() const
{
    return heures{};
}

void ue_composee::afficher(afficheur&) const
{
}

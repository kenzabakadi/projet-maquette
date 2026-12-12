//
// Created by Kenza B on 01/12/2026.
//

#include "ue_choix.h"

ue_choix::ue_choix (const std::string& code, const std::string& intitule, int ects, double coefficient) :
    ue{code, intitule, ects, coefficient}
{}


heures ue_choix::volume_horaire() const
{
    return heures{};
}


void ue_choix::afficher(afficheur&) const{}

int ue_choix::nombre_elements() const
{
    return 0;
}

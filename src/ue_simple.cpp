//
// Created by Kenza B on 01/12/2026.
//

#include "ue_simple.h"
#include "afficheur.h"

ue_simple::ue_simple(const std::string& code, const std::string& intitule,
                     int ects, double coefficient, const heures& h) :
    ue{code, intitule, ects, coefficient}, d_heures{h}
{
}

heures ue_simple::volume_horaire() const
{
    return d_heures;
}

void ue_simple::afficher(afficheur& a) const
{
    a.afficher_ue_simple(*this);
}

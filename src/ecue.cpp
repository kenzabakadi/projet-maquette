//
// Created by Kenza B on 01/12/2026.
//

#include "ecue.h"
#include "afficheur.h"

ecue::ecue(const std::string& intitule, double coefficient, const heures& h) :
    element{intitule, coefficient}, d_heures{h}
{
}

heures ecue::volume_horaire() const
{
    return d_heures;
}

void ecue::afficher(afficheur& a) const
{
    a.afficher_ecue(*this);
}

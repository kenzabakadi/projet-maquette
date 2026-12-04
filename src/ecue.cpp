//
// Created by Kenza B on 01/12/2026.
//

#include "ecue.h"

ecue::ecue(const std::string& intitule, double coefficient) :
    d_intitule{intitule}, d_coefficient{coefficient}
{
}

std::string ecue::intitule() const
{
    return d_intitule;
}

double ecue::coefficient() const
{
    return d_coefficient;
}

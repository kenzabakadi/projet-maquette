//
// Created by Kenza B on 01/12/2026.
//

#include "ue_simple.h"

ue_simple::ue_simple(const std::string& code, const std::string& intitule,
                     int credits, double coefficient) :
    d_code{code}, d_intitule{intitule},
    d_credits{credits}, d_coefficient{coefficient}
{
}

std::string ue_simple::code() const
{
    return d_code;
}

std::string ue_simple::intitule() const
{
    return d_intitule;
}

int ue_simple::credits() const
{
    return d_credits;
}

double ue_simple::coefficient() const
{
    return d_coefficient;
}
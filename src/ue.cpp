//
// Created by Kenza B on 01/12/2026.
//

#include "ue.h"

ue::ue(const std::string& code, const std::string& intitule, int ects, double coefficient) :
    element{intitule, coefficient}, d_code{code}, d_ects{ects}
{
}

std::string ue::code() const
{
    return d_code;
}

int ue::ects() const
{
    return d_ects;
}

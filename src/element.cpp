//
// Created by Kenza B on 03/12/2026.
//

#include "element.h"

element::element(const std::string& intitule, double coefficient) :
    d_intitule{intitule}, d_coefficient{coefficient}
{
}

element::~element()
{
}

std::string element::intitule() const
{
    return d_intitule;
}

double element::coefficient() const
{
    return d_coefficient;
}

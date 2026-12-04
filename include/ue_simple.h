//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_UE_SIMPLE_H
#define PROJET_MAQUETTE_UE_SIMPLE_H

#include <string>

class ue_simple
{
public:
    ue_simple(const std::string& code, const std::string& intitule,
              int credits, double coefficient);

    std::string code() const;
    std::string intitule() const;
    int credits() const;
    double coefficient() const;

private:
    std::string d_code;
    std::string d_intitule;
    int d_credits;
    double d_coefficient;
};

#endif //PROJET_MAQUETTE_UE_SIMPLE_H
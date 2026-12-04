//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_ECUE_H
#define PROJET_MAQUETTE_ECUE_H

#include <string>

class ecue
{
public:
    ecue(const std::string& intitule, double coefficient);

    std::string intitule() const;
    double coefficient() const;

private:
    std::string d_intitule;
    double d_coefficient;
};


#endif //PROJET_MAQUETTE_ECUE_H

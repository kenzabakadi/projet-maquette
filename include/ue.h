//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_UE_H
#define PROJET_MAQUETTE_UE_H

#include "element.h"
#include <string>


class ue : public element
{
public:
    ue(const std::string& code, const std::string& intitule, int ects, double coefficient);

    std::string code() const;
    int ects() const;

private:
    std::string d_code;
    int d_ects;
};


#endif //PROJET_MAQUETTE_UE_H

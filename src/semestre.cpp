//
// Created by Kenza B on 01/12/2026.
//

#include "semestre.h"

semestre::semestre (const std::string& intitule) :
d_intitule {intitule}
{}

std::string semestre::intitule () const {
    return d_intitule;
}

int semestre::nombre_ue () const {
    return 0;
}
//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_ELEMENT_H
#define PROJET_MAQUETTE_ELEMENT_H

#include "heures.h"
#include <string>

class afficheur;


class element
{
public:
    element(const std::string& intitule, double coefficient);
    virtual ~element();

    std::string intitule() const;
    double coefficient() const;

    virtual heures volume_horaire() const = 0;
    virtual void afficher(afficheur& a) const = 0;

private:
    std::string d_intitule;
    double d_coefficient;
};


#endif //PROJET_MAQUETTE_ELEMENT_H

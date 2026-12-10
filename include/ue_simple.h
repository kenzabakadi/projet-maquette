//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_UE_SIMPLE_H
#define PROJET_MAQUETTE_UE_SIMPLE_H

#include "ue.h"
#include "heures.h"
#include <string>

class afficheur;


class ue_simple : public ue
{
public:
    ue_simple(const std::string& code, const std::string& intitule,
              int ects, double coefficient, const heures& h);

    heures volume_horaire() const override;
    void afficher(afficheur& a) const override;

private:
    heures d_heures;
};


#endif //PROJET_MAQUETTE_UE_SIMPLE_H

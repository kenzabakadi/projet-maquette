//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_ECUE_H
#define PROJET_MAQUETTE_ECUE_H

#include "element.h"
#include "heures.h"
#include <string>

class afficheur;


class ecue : public element
{
public:
    ecue(const std::string& intitule, double coefficient, const heures& h);

    heures volume_horaire() const override;
    void afficher(afficheur& a) const override;

private:
    heures d_heures;
};


#endif //PROJET_MAQUETTE_ECUE_H

//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_UE_CHOIX_H
#define PROJET_MAQUETTE_UE_CHOIX_H



#include "ue.h"
#include"heures.h"
#include <memory>
#include <string>
#include <vector>

class afficheur;


class ue_choix : public ue
{
public:
    ue_choix (const std::string& code, const std::string& intitule,
int ects, double coefficient);
    heures volume_horaire() const override;
    void afficher(afficheur& a) const override;
    int nombre_elements() const;
    void ajoute_element(std::unique_ptr<element> e);
    const element& element_numero(int position) const;


private:
    std::vector<std::unique_ptr<element>> d_elements;
};

#endif //PROJET_MAQUETTE_UE_CHOIX_H

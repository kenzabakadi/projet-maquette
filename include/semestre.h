//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_SEMESTRE_H
#define PROJET_MAQUETTE_SEMESTRE_H

#include <string>
#include <vector>
#include <memory>
#include "ue.h"
class afficheur;

class semestre
{
public :
    semestre (const std::string& intitule);
    std::string intitule () const;
    int nombre_ue () const;
    void ajoute_ue(std::unique_ptr <ue> u);
    void enleve_ue(const std::string& intitule);
    const ue& ue_numero(int position) const;
    void afficher(afficheur& a) const;
private :
    std::string d_intitule;
    std::vector<std::unique_ptr<ue>> d_ues;

};


#endif //PROJET_MAQUETTE_SEMESTRE_H

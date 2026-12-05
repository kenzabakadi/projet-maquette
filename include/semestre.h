//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_SEMESTRE_H
#define PROJET_MAQUETTE_SEMESTRE_H

#include <string>

class semestre
{
public :
    semestre (const std::string& intitule);
    std::string intitule () const;
    int nombre_ue () const;

private :
    std::string d_intitule;

};


#endif //PROJET_MAQUETTE_SEMESTRE_H

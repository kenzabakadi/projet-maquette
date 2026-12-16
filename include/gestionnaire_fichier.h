//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_GESTIONNAIRE_FICHIER_H
#define PROJET_MAQUETTE_GESTIONNAIRE_FICHIER_H

#include <istream>
#include <memory>
class maquette;
class semestre;
class ue;
class ecue;

class gestionnaire_fichier
{
public:
    static void sauvegardeMaquette(const maquette& m, std::ostream& ost);
    static maquette chargeMaquette(std::istream& ist);

private:
    static void sauvegardeSemestre(const semestre& s, std::ostream& ost);
    static void sauvegardeUE(const ue& u, std::ostream& ost);
    static void sauvegardeECUE(const ecue& ec, std::ostream& ost);
    static std::unique_ptr<ue> chargeUE(std::istream& ist);
    static std::unique_ptr<ecue> chargeECUE(std::istream& ist);
    
};


#endif //PROJET_MAQUETTE_GESTIONNAIRE_FICHIER_H

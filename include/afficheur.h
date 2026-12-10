//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_AFFICHEUR_H
#define PROJET_MAQUETTE_AFFICHEUR_H

class maquette;
class semestre;
class ue_simple;
class ue_composee;
class ue_choix;
class ecue;


class afficheur
{
public:
    virtual ~afficheur() {}

    virtual void debut_maquette(const maquette& m) = 0;
    virtual void fin_maquette(const maquette& m) = 0;

    virtual void debut_semestre(const semestre& s) = 0;
    virtual void fin_semestre(const semestre& s) = 0;

    virtual void afficher_ue_simple(const ue_simple& u) = 0;

    virtual void debut_ue_composee(const ue_composee& u) = 0;
    virtual void fin_ue_composee(const ue_composee& u) = 0;

    virtual void debut_ue_choix(const ue_choix& u) = 0;
    virtual void fin_ue_choix(const ue_choix& u) = 0;

    virtual void afficher_ecue(const ecue& e) = 0;
};


#endif //PROJET_MAQUETTE_AFFICHEUR_H

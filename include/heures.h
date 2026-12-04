//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_HEURES_H
#define PROJET_MAQUETTE_HEURES_H


class heures
{
public:
    heures();
    heures(int ci, int cm, int td, int tp);

    int ci() const;
    int cm() const;
    int td() const;
    int tp() const;

    heures operator+(const heures& h) const;
    heures maximum(const heures& h) const;

private:
    int d_ci;
    int d_cm;
    int d_td;
    int d_tp;
};


#endif //PROJET_MAQUETTE_HEURES_H

//
// Created by Kenza B on 01/12/2026.
//

#include "semestre.h"
#include "afficheur.h"

semestre::semestre (const std::string& intitule) :
d_intitule {intitule}
{}

std::string semestre::intitule () const {
    return d_intitule;
}

int semestre::nombre_ue () const {
    return d_ues.size();
}

void semestre::ajoute_ue(std::unique_ptr <ue> u) {
    d_ues.push_back(std::move(u));
}

void semestre::enleve_ue(const std::string& intitule) {
    for (std::size_t i = 0; i<d_ues.size(); ++i) {
        if (d_ues[i]->intitule()==intitule) {
            d_ues.erase(d_ues.begin()+i);
            return;
        }
    }
}

const ue& semestre::ue_numero(int position) const {
    return *d_ues[position];
}

void semestre::afficher(afficheur& a) const {
    a.debut_semestre(*this);
    for (const auto& u : d_ues) {
        u->afficher(a);
    }
    a.fin_semestre(*this);
}
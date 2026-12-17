//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_AFFICHEUR_TEXTE_H
#define PROJET_MAQUETTE_AFFICHEUR_TEXTE_H

#include "afficheur.h"
#include <ostream>
#include <string>


// Affiche une maquette en texte simple : une ligne par élément,
// indentée de 2 espaces par niveau d'imbrication.
class afficheur_texte : public afficheur
{
public:
    explicit afficheur_texte(std::ostream& os);

    void debut_maquette(const maquette& m) override;
    void fin_maquette(const maquette& m) override;

    void debut_semestre(const semestre& s) override;
    void fin_semestre(const semestre& s) override;

    void afficher_ue_simple(const ue_simple& u) override;

    void debut_ue_composee(const ue_composee& u) override;
    void fin_ue_composee(const ue_composee& u) override;

    void debut_ue_choix(const ue_choix& u) override;
    void fin_ue_choix(const ue_choix& u) override;

    void afficher_ecue(const ecue& e) override;

private:
    void ecrire_ligne(const std::string& texte);

    std::ostream& d_os;
    int d_niveau;
};


#endif //PROJET_MAQUETTE_AFFICHEUR_TEXTE_H

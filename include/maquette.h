//
// Created by Kenza B on 01/12/2026.
//

#ifndef PROJET_MAQUETTE_MAQUETTE_H
#define PROJET_MAQUETTE_MAQUETTE_H

#include "semestre.h"
#include <memory>

class ue;
class afficheur;

enum class NumeroSemestre { S1, S2 };
class maquette
{
public:
  maquette(const std::string& intitule, const std::string& intituleSemestre1, const std::string& intituleSemestre2);
  std::string intitule() const;
  void ajouteUE(NumeroSemestre numero, std::unique_ptr<ue> ue);
  void enleveUE(NumeroSemestre numero, const std::string& intitule);
  const semestre& semestreNumero(NumeroSemestre numero) const;
  void afficher(afficheur& a) const;
private:
  std::string d_intitule;
  semestre d_semestre1;
  semestre d_semestre2;
};


#endif //PROJET_MAQUETTE_MAQUETTE_H

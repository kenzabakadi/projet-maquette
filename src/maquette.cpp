//
// Created by Kenza B on 01/12/2026.
//

#include "maquette.h"
#include "afficheur.h"
#include <stdexcept>

maquette::maquette(const std::string& intitule, const std::string& intituleSemestre1, const std::string& intituleSemestre2)
: d_intitule {intitule},
  d_semestre1 {intituleSemestre1},
  d_semestre2 {intituleSemestre2}
{}

std::string maquette::intitule() const
{
  return d_intitule;
}

void maquette::ajouteUE(NumeroSemestre numero, std::unique_ptr<ue> ue)
{
  switch (numero)
  {
    case NumeroSemestre::S1:
    {
      d_semestre1.ajoute_ue(std::move(ue));
      break;
    }
    case NumeroSemestre::S2:
    {
      d_semestre2.ajoute_ue(std::move(ue));
      break;
    }
  }
}

void maquette::enleveUE(NumeroSemestre numero, const std::string& intitule)
{
  switch (numero)
  {
    case NumeroSemestre::S1:
    {
      d_semestre1.enleve_ue(intitule);
      break;
    }
    case NumeroSemestre::S2:
    {
      d_semestre2.enleve_ue(intitule);
      break;
    }
  }
}

const semestre& maquette::semestreNumero(NumeroSemestre numero) const
{
  switch (numero)
  {
    case NumeroSemestre::S1:
    {
      return d_semestre1;
    }
    case NumeroSemestre::S2:
    {
      return d_semestre2;
    }
    default:
    {
      throw std::invalid_argument("Numero de semestre invalide");
    }
  }
}

void maquette::afficher(afficheur& a) const
{
  a.debut_maquette(*this);
  d_semestre1.afficher(a);
  d_semestre2.afficher(a);
  a.fin_maquette(*this);
}

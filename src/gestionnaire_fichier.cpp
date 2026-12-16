//
// Created by Kenza B on 01/12/2026.
//

#include "gestionnaire_fichier.h"
#include "ecue.h"
#include "maquette.h"
#include "semestre.h"
#include "ue.h"
#include "ue_choix.h"
#include "ue_composee.h"
#include "ue_simple.h"
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <utility>

void gestionnaire_fichier::sauvegardeMaquette(const maquette& m, std::ostream& ost)
{
    ost << "Maquette\n";
    sauvegardeSemestre(m.semestreNumero(NumeroSemestre::S1), ost);
    sauvegardeSemestre(m.semestreNumero(NumeroSemestre::S2), ost);
}

void gestionnaire_fichier::sauvegardeSemestre(const semestre& s, std::ostream& ost)
{
    //utilisation de std::quoted pour faciliter la lecture des intitules avec espaces
    ost << "Semestre " << std::quoted(s.intitule()) <<  " " << s.nombre_ue() << '\n';
    for (int i {0}; i < s.nombre_ue(); ++i)
    {
        sauvegardeUE(s.ue_numero(i), ost);
    }
}

void gestionnaire_fichier::sauvegardeUE(const ue& u, std::ostream& ost)
{
    const heures h {u.volume_horaire()};
    if (const auto* simple = dynamic_cast<const ue_simple*>(&u))
    {
        ost << "UE_Simple " << simple->code() << " " << std::quoted(simple->intitule()) << " "
            << simple->ects() << " " << simple->coefficient() << " " << h.ci() << " "
            << h.cm() << " " << h.td() << " " << h.tp() << '\n';
    }
    else
    {
        if (const auto* composee = dynamic_cast<const ue_composee*>(&u))
        {
            ost << "UE_Composee " << composee->code() << " " << std::quoted(composee->intitule()) << " "
                << composee->ects() << " " << composee->coefficient() << " " << composee->nombre_elements() << '\n';

            for (int i {0}; i < composee->nombre_elements(); ++i)
            {
                const element& elem {composee->element_numero(i)};
                const auto* ecu {dynamic_cast<const ecue*>(&elem)};
                if (!ecu)
                {
                    throw std::runtime_error("ECUE incorrecte");
                }
                sauvegardeECUE(*ecu, ost);
            }
        }
        else
        {
            if (const auto* choix = dynamic_cast<const ue_choix*>(&u))
            {
                ost << "UE_Choix " << choix->code() << " " << std::quoted(choix->intitule()) << " "
                    << choix->ects() << " " << choix->coefficient() << " "
                    << choix->nombre_elements() << '\n';

                for (int i {0}; i < choix->nombre_elements(); ++i)
                {
                    const element& elem {choix->element_numero(i)};
                    const auto* ueContenue {dynamic_cast<const ue*>(&elem)};
                    if (!ueContenue)
                    {
                        throw std::runtime_error("UE_Contenue incorrecte");
                    }

                    sauvegardeUE(*ueContenue, ost);
                }
            }
        }
    }
}

void gestionnaire_fichier::sauvegardeECUE(const ecue& ec, std::ostream& ost)
{
    const heures h {ec.volume_horaire()};

    ost << "ECUE " << std::quoted(ec.intitule()) << " " << ec.coefficient() << " "
        << h.ci() << " " << h.cm() << " " << h.td() << " " << h.tp() << '\n';
}

maquette gestionnaire_fichier::chargeMaquette(std::istream& ist)
{
    std::string maq;
    ist >> maq;
    if (maq != "Maquette")
    {
        throw std::runtime_error("Erreur titre maquette");
    }

    std::string semestre, intituleS1;
    int nbUE;
    ist >> semestre >> std::quoted(intituleS1) >> nbUE;
    if (semestre != "Semestre" || nbUE < 0)
    {
        throw std::runtime_error("Erreur semestre 1");
    }

    std::vector<std::unique_ptr<ue>> uesS1;

    for (int i {0}; i < nbUE; ++i)
    {
        uesS1.push_back(chargeUE(ist));
    }

    std::string intituleS2;
    ist >> semestre >> std::quoted(intituleS2) >> nbUE;
    if (semestre != "Semestre" || nbUE < 0)
    {
        throw std::runtime_error("Erreur semestre 2");
    }

    maquette m {intituleS1, intituleS2};
    for (auto& u : uesS1)
    {
        m.ajouteUE(NumeroSemestre::S1, std::move(u));
    }

    for (int i {0}; i < nbUE; ++i)
    {
        m.ajouteUE(NumeroSemestre::S2, chargeUE(ist));
    }

    return m;    
}

std::unique_ptr<ue> gestionnaire_fichier::chargeUE(std::istream& ist)
{
    std::string type, code, intitule;
    int ects;
    double coef;

    ist >> type >> code >> std::quoted(intitule) >> ects >> coef;

    if (ects < 0 || coef < 0)
    {
        throw std::runtime_error("Erreur UE");
    }

    if (type == "UE_Simple")
    {
        int ci, cm, td, tp;
        ist >> ci >> cm >> td >> tp;

        return std::make_unique<ue_simple>(code, intitule, ects, coef, heures {ci, cm, td, tp});
    }
    else
    {
        if (type == "UE_Composee")
        {
            int nb;
            ist >> nb;
            if (nb < 0)
            {
                throw std::runtime_error("Erreur nombre ECUE incorrect");
            }

            auto ueComposee {std::make_unique<ue_composee>(code, intitule, ects, coef)};
            for (int i {0}; i < nb; ++i)
            {
                ueComposee->ajoute_element(chargeECUE(ist));
            }

            return ueComposee;
        }
        else
        {
            if (type == "UE_Choix")
            {
                int nb;
                ist >> nb;
                if (nb < 0)
                {
                    throw std::runtime_error("erreur nombre UE a choix incorrect");
                }

                auto ueChoix {std::make_unique<ue_choix>(code, intitule, ects, coef)};
                for (int i {0}; i < nb; ++i)
                {
                    ueChoix->ajoute_element(chargeUE(ist));
                }

                return ueChoix;
            }
            else
            {
                throw std::runtime_error("UE incorrect: " + type);
            }
        }
    }
}

std::unique_ptr<ecue> gestionnaire_fichier::chargeECUE(std::istream& ist)
{
    std::string type, intitule;
    double coef;
    int ci, cm, td, tp;
    ist >> type >> std::quoted(intitule) >> coef >> ci >> cm >> td >> tp;
    if (type != "ECUE")
    {
        throw std::runtime_error("Erreur ECUE");
    }

    return std::make_unique<ecue>(intitule, coef, heures {ci, cm , td, tp});
}
//
// Created by Kenza B on 01/12/2026.
//

#include "heures.h"
#include <algorithm>

heures::heures() : d_ci{0}, d_cm{0}, d_td{0}, d_tp{0}
{
}

heures::heures(int ci, int cm, int td, int tp) :
    d_ci{ci}, d_cm{cm}, d_td{td}, d_tp{tp}
{
}

int heures::ci() const
{
    return d_ci;
}

int heures::cm() const
{
    return d_cm;
}

int heures::td() const
{
    return d_td;
}

int heures::tp() const
{
    return d_tp;
}

heures heures::operator+(const heures& h) const
{
    return heures{d_ci + h.d_ci, d_cm + h.d_cm, d_td + h.d_td, d_tp + h.d_tp};
}

heures heures::maximum(const heures& h) const
{
    return heures{std::max(d_ci, h.d_ci), std::max(d_cm, h.d_cm),
                  std::max(d_td, h.d_td), std::max(d_tp, h.d_tp)};
}

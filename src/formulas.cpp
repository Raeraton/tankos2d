#include "formulas.h"
#include "consts.h"

#include <cmath>


double grav_value( double h ){
    double R = 6371000.0 / (6371000.0 + h);
    return consts::grav_const*( R*R );
}

double density( double h ){
    return consts::presure_at_sea_level * exp( -1.0 * consts::grav_const *  0.02896968 * h / (287.05 * consts::temperature) );
}

double drag_force( double h, double drag_c, double reference_area, double velocity ){
    return 0.5 * drag_c * density(h) * reference_area * velocity * velocity;
}
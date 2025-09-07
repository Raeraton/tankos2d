#ifndef BULLETS_H
#define BULLETS_H

#include "game.h"

namespace game::bullets{
    
    typedef int (*Bullet)(Tank&, Tank&);

    Bullet get_bullet( int weapon_type );

    int default_bullet( Tank& shooter, Tank& other );
    int mortar_bullet( Tank& shooter, Tank& other );
    int rocket_bullet( Tank& shooter, Tank& other );

}


#endif
#ifndef GAME_H
#define GAME_H

#include <string>

namespace game{

    struct Tank{
        double pos;
        double dir;
        double health;

        double fuel;

        unsigned short mortar_ammo;
        unsigned short rocket_ammo;

        static Tank create( double pos, double dir ){
            Tank o;
            o.pos = pos;
            o.dir = dir;
            o.health = 100;
            o.fuel = 100;
            o.mortar_ammo = 25;
            o.rocket_ammo = 25;

            return o;
        }
    };


    int gameloop_pvp( const std::string& player_1_name, const std::string& player_2_name );
    int gameloop_pve();
    

}

#endif
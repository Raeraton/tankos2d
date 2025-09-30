#ifndef GAME_H
#define GAME_H

#include <string>

namespace game{

    int gameloop_pvp( const std::string& player_1_name, const std::string& player_2_name );
    int gameloop_pve();

    void settings();
    

}

#endif
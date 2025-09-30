#include <iostream>

#include "game.h"
#include "ui.hpp"



int main(void){
    
    bool run = true;
    while( run ){
        auto ch = ui::menu("----------\nTANKOS IZÉ\n----------", { "pvp", "pve", "settings", "kilépés" } );

        switch (ch){
        case 0:{
            auto player_1_name = ui::input_line( "1. játékos név: " );
            auto player_2_name = ui::input_line( "2. játékos név: " );
            int ret = game::gameloop_pvp( player_1_name, player_2_name );
            ui::get_printer() << "A játék kimenetele " << ret << ui::Printer::endl;
            break;
        }

        case 1:
            game::gameloop_pve();
            break;

        case 2:
            game::settings();
            break;

        default:
            run = false;
            break;
        }

    }

    return 0;
}
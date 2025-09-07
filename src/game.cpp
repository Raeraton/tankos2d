#include "ui.hpp"
#include "game.h"
#include "consts.h"
#include "bullets.h"


std::string get_weapon_name( int wt ){
    if( wt == 0 ) return "Alap";
    if( wt == 1 ) return "Mortár";
    if( wt == 2 ) return "Rakéta";

    return "null";
}

unsigned short get_weapon_amount( const game::Tank& tank, int wt ){
    if( wt == 0 ) return -1;
    if( wt == 1 ) return tank.mortar_ammo;
    if( wt == 2 ) return tank.rocket_ammo;

    return 0;
}

void weapon_amount_sub( game::Tank& tank, int wt ){
    if( wt == 1 ) --tank.mortar_ammo;
    if( wt == 2 ) --tank.rocket_ammo;

}


/// @return 0 -> miss,   1 -> hit other,   2 -> hit self
int shoot( game::Tank& shooter, game::Tank& other, int weapon_type ){
    if( get_weapon_amount( shooter, weapon_type ) == 0 ) return -1;
    weapon_amount_sub( shooter, weapon_type );

    auto bullet = game::bullets::get_bullet(weapon_type);

    return bullet( shooter, other );
}

/// @param dir - 'e' -> forvard   'h' -> backward
/// @return travelled dist
double move( game::Tank& tank, double dist, char dir ){
    
    double max_range = tank.fuel / consts::fuel_cons;
    if( dist > max_range ) dist = max_range;

    tank.fuel -= dist * consts::fuel_cons;
    tank.pos += ( dir == 'e' )  ? dist : -1.0*dist;

    return dist;
    
}



void player_turn( game::Tank& t1, const std::string& n1, game::Tank& t2, const std::string& n2 ){
    int weapon_type = -1;
    
    
    ui::get_printer() << n1 << " köre" << ui::Printer::endl;

    bool ndone = true;  // not done
    while(ndone){

        auto ch = ui::menu( n1, { "lövés", "fegyver választás", "mozgás", "irány beálítása", "exit" } );

        switch (ch){

        case 0:{
            int ret = shoot( t1, t2, weapon_type );
            if( ret == 1 ){
                ui::get_printer() << n2 << " eltalálva " << get_weapon_name( weapon_type ) << ui::Printer::endl;
                ndone = false;
            }else if( ret > 1 ){
                ui::get_printer() << "eltalálta önmagát " << get_weapon_name( weapon_type ) << ui::Printer::endl;
                ndone = false;
            }else if( ret == 0 ){
                ui::get_printer() << "nem talált el semmit" << ui::Printer::endl;
                ndone = false;
            }

            break;
        }case 1:{

            weapon_type = ui::menu( "fegyverek", {"alap", "mortár", "rakéta"} );
            ui::get_printer() << get_weapon_name( weapon_type ) << " kiválaszva" << ui::Printer::endl;

            break;
        }case 2:{

            auto dist = ui::input<double>( "Távolság: " );
            auto line = ui::input_line( "Elöre vagy Hátra: " );

            char dir = 0;
            for( auto letter : line ){
                if( letter == 'e'  ||  letter == 'E' ){
                    dir = 'e';
                    break;
                }if( letter == 'h'  || letter == 'H' ){
                    dir = 'h';
                    break;
                }
            }

            dist = move( t1, dist, dir );

            ui::get_printer() << dist << " mozogva " << ( dir=='e' ? "előre" : "hátra" ) << ui::Printer::endl;
            break;

        }case 3:{
            t1.dir = ui::input<double>( "Irány: " ) * consts::deg2rad;
            ui::get_printer() << "uj irány: " << t1.dir * consts::rad2deg << ui::Printer::endl;
            break;
        }case 4:{
            ui::get_printer() << n1 << "feladta" << ui::Printer::endl;
            t1.health = -1;
            ndone = false;
        }

        default:
            break;
        }



    }

}


bool is_match_ended( const game::Tank& t1, const game::Tank& t2 ){
    return t1.health <= 0  ||  t2.health <= 0;
}

void print_game_info( game::Tank& t1, const std::string& n1, game::Tank& t2, const std::string& n2 ){
    ui::get_printer()   << n1 << ":\n\t"
                        << "pozíció: " << t1.pos << "\n\t"
                        << "irány: " << t1.dir * consts::rad2deg << "\n\t"
                        << "élet: " << t1.health << "\n\t"
                        << "üzemangyag: " << t1.fuel << "\n\t"
                        << "mortar lövedék: " << t1.mortar_ammo
                        << "\n\trakéta: " << t1.rocket_ammo
                        << ui::Printer::endl;
    
    ui::get_printer()   << n2 << ":\n\t"
                        << "pozíció: " << t2.pos << "\n\t"
                        << "irány: " << t2.dir * consts::rad2deg << "\n\t"
                        << "élet: " << t2.health << "\n\t"
                        << "üzemangyag: " << t2.fuel << "\n\t"
                        << "mortar lövedék: " << t2.mortar_ammo 
                        << "\n\trakéta: " << t2.rocket_ammo
                        << ui::Printer::endl;
}


namespace game{

    int gameloop_pvp( const std::string& player_1_name, const std::string& player_2_name ){

        auto tank1 = Tank::create(0, 0);
        auto tank2 = Tank::create( 1000, 180*consts::deg2rad );

        size_t round_idx = 1;
        bool run = true;
        while (run){
            ui::get_printer() << "\n\n\n\n\n\n\n\n\n\n" << round_idx << "th round" << ui::Printer::endl;

            print_game_info(tank1, player_1_name, tank2, player_2_name);
            player_turn( tank1, player_1_name, tank2, player_2_name );
            ui::get_printer().clear();

            ui::get_printer() << "\n\n\n" << ui::Printer::endl;

            print_game_info(tank1, player_1_name, tank2, player_2_name);
            player_turn( tank2, player_2_name, tank1, player_1_name );
            ui::get_printer().clear();

            run = !is_match_ended( tank1, tank2 );

            ++round_idx;
        }
 
        return 0;

    }

    int gameloop_pvp(){
        return 0;
    }

}
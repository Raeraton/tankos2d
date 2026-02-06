#include <map>
#include <random>

#include "ui.hpp"
#include "game.h"
#include "consts.h"
#include "objects.h"



double ai_spread_in_degree = 0.5;
double time_speed = 1.0;
void game::settings(){

    bool not_done = true;
    while( not_done ){

        auto option = ui::menu( "Settings", { "AI aim spread", "Sim speed", "done" } );

        switch( option ){
        case 0:

            ai_spread_in_degree = ui::input<double>("Enter new value (in degree): ");
            std::cout << "AI aim spread: " << ai_spread_in_degree << '\n';
            break;
        
        case 1:

            time_speed = ui::input<double>("Enter new value: ");
            std::cout << "Simulation speed: " << time_speed << '\n';
            break;

        default:
            not_done = false;
            break;
        }

    }

}



/// @return 0 -> miss,   1 -> hit other,   2 -> hit self
int shoot( game::Tank& shooter, game::Tank& other, int weapon_type, game::Vector2* pos=nullptr ){
    if( weapon_type == -1 ) return -1;
    if( shooter.weapons[weapon_type].amount == 0 ) return -1;
    shooter.weapons[weapon_type].amount--;

    if( pos == nullptr ){
        static game::Vector2 pos____;
        return shooter.weapons[weapon_type].run( shooter, other, pos____, time_speed );
    }

    return shooter.weapons[weapon_type].run( shooter, other, *pos, time_speed );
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
                ui::get_printer() << n2 << " eltalálva " << t1.weapons[weapon_type].name << ui::Printer::endl;
                std::cout << (char)7 << std::flush;
                ndone = false;
            }else if( ret > 1 ){
                ui::get_printer() << "eltalálta önmagát " << t1.weapons[weapon_type].name << ui::Printer::endl;
                std::cout << (char)7 << std::flush;
                ndone = false;
            }else if( ret == 0 ){
                ui::get_printer() << "nem talált el semmit" << ui::Printer::endl;
                ndone = false;
            }

            break;
        }case 1:{
            std::vector<std::string> weps;
            for( auto& w : t1.weapons ){ weps.push_back(w.name); }
            weapon_type = ui::menu( "fegyverek", weps );
            ui::get_printer() << t1.weapons[weapon_type].name << " kiválaszva" << ui::Printer::endl;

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





game::Vector2 optimal_dir( double dist, bool is_signed, std::vector<game::Vector2>& mem ){
    if( mem.size() == 0 ) return { .x= -1, .y= 45.0 * consts::deg2rad };

    double min = fabs( dist - mem[0].x );
    double mdist = mem[0].x;
    double angle = mem[0].y;
    for( size_t i=1;  i<mem.size();  ++i ){
        double d = fabs( dist - mem[i].x );
        if( d < min ){
            min = d;
            mdist = mem[i].x;
            angle = mem[i].y;
        }
    }

    angle = ( is_signed ) ? 180-(angle*consts::rad2deg) : (angle*consts::rad2deg);

    return { mdist,  angle * consts::deg2rad };

}
double get_spread( int weapon_type ){
    static std::random_device rd;
    static std::mt19937 mt{rd()};
    
    std::uniform_real_distribution<double> dst(  -1*ai_spread_in_degree, ai_spread_in_degree );
    
    return dst(mt) * consts::deg2rad;

}

char bot_move_aim( game::Tank& t1, const game::Tank& t2, double targeted_dist ){
    double dist = fabs( t1.pos - t2.pos );
    double to_move = fabs( dist - targeted_dist );

    char dir;
    if( t1.pos < t2.pos ){
        if( dist < targeted_dist ){
            return 'h';
        }else{
            return 'e';
        }
    }else{
        if( dist < targeted_dist ){
            return 'e';
        }else{
            return 'h';
        }
    }
}


void bot_turn( game::Tank& t1, game::Tank& t2, std::vector<std::vector<game::Vector2>>& mem ){
    ui::get_printer() << "gép köre" << ui::Printer::endl;

    double dist = t2.pos - t1.pos;
    bool sign = dist < 0;
    dist = fabs(dist);


    int weapon_type = 0;
    if( dist > 3000  &&  t1.weapons[2].amount > 0 ){
        weapon_type = 2;
    }else if( dist > 750  &&  t1.weapons[1].amount > 0 ){
        weapon_type = 1;
    }
    ui::get_printer() << t1.weapons[weapon_type].name << " kiválaszva" << ui::Printer::endl;

    game::Vector2 ret = optimal_dir( dist, sign, mem[weapon_type] );
    t1.dir = ret.y + get_spread( weapon_type );
    ui::get_printer() << "uj irány: " << t1.dir * consts::rad2deg << ui::Printer::endl;

    dist = fabs( ret.x-dist );
    char dir = bot_move_aim( t1, t2, ret.x );
    move( t1, dist, dir  );
    ui::get_printer() << dist << " mozogva " << ( dir=='e' ? "előre" : "hátra" ) << ui::Printer::endl;
    

    int rv = shoot( t1, t2, weapon_type, &ret );
    if( rv != 0 ) std::cout << (char)7 << std::flush;
    mem[weapon_type].push_back( { .x=fabs(t1.pos-ret.x), .y=t1.dir } );


}




bool is_match_ended( const game::Tank& t1, const game::Tank& t2 ){
    return t1.health <= 0  ||  t2.health <= 0;
}

void print_game_info( game::Tank& t1, const std::string& n1, game::Tank& t2, const std::string& n2 ){
    ui::get_printer()   << n1
                        << ":\n\tpozíció: " << t1.pos
                        << "\n\tirány: " << t1.dir * consts::rad2deg
                        << "\n\télet: " << t1.health
                        << "\n\tüzemangyag: " << t1.fuel;
    for( auto& w : t1.weapons ){
        ui::get_printer() << "\n\t" << w.name << ": " << w.amount;
    }
    ui::get_printer() << '\n' << ui::Printer::endl;
    

    ui::get_printer()   << n2
                        << ":\n\tpozíció: " << t2.pos
                        << "\n\tirány: " << t2.dir * consts::rad2deg
                        << "\n\télet: " << t2.health
                        << "\n\tüzemangyag: " << t2.fuel;
    for( auto& w : t2.weapons ){
        ui::get_printer() << "\n\t" << w.name << ": " << w.amount;
    }
    ui::get_printer() << '\n' << ui::Printer::endl;
    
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

    int gameloop_pve(){

        auto tank1 = Tank::create(0, 0);
        auto tank2 = Tank::create( 1000, 180*consts::deg2rad );
        std::vector<std::vector<Vector2>> ai_knowledge = {
            calc_default(),
            calc_mortar(),
            calc_rocket()
        };

        /*int ___DDD = 0;
        for( auto& l : ai_knowledge ){
            for( auto& a : l ){
                std::cout << "(x: " << a.x << ", y: " << a.y << ")\n"; 
            }
            std::cout << ___DDD++ << "\n";
        }*/  // for later debugging

        size_t round_idx = 1;
        bool run = true;
        while (run){
            ui::get_printer() << "\n\n\n\n\n\n\n\n\n\n" << round_idx << "th round" << ui::Printer::endl;

            print_game_info(tank1, "játékos", tank2, "gép");
            player_turn( tank1, "játékos", tank2, "gép" );
            ui::get_printer().clear();

            ui::get_printer() << "\n\n\n" << ui::Printer::endl;

            print_game_info(tank1, "játékos", tank2, "gép");
            bot_turn( tank2, tank1, ai_knowledge );
            ui::get_printer().clear();

            run = !is_match_ended( tank1, tank2 );

            ++round_idx;
        }
 
        return 0;

    }

}
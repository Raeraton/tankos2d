#include "objects.h"
#include "consts.h"
#include "formulas.h"
#include "ui.hpp"

#include <cmath>
#include <chrono>
#include <fstream>



void move_bullet( game::Vector2& pos, game::Vector2& velocity, double delta_time, double mass, double drag_c, double reference_area ){
    // update pos
    pos += velocity * delta_time;
    
    // update vel
    velocity.y -=  grav_value( pos.y ) * delta_time;

    double vel = sqrt( velocity.x*velocity.x + velocity.y*velocity.y );

    double drag_vel = drag_force( pos.y, drag_c, reference_area, vel ) / mass * delta_time;
    game::Vector2 temp = velocity;
    temp *= -1.0/vel;
    temp *= drag_vel;

    velocity += temp;
    
}

void move_rocket( game::Vector2& pos, game::Vector2& velocity, double delta_time, double mass, double drag_c, double reference_area, double thrust ){
    // update pos
    pos += velocity * delta_time;
    
    // update vel
    velocity.y -=  grav_value( pos.y ) * delta_time;

    
    double vel = sqrt( velocity.x*velocity.x + velocity.y*velocity.y );

    double rocket_asc = thrust / mass * delta_time;
    game::Vector2 temp = velocity;
    temp *= 1.0/vel;
    velocity += temp * rocket_asc;

    double drag_vel = drag_force( pos.y, drag_c, reference_area, vel ) / mass * delta_time;
    temp = velocity;
    temp *= -1.0/vel;
    temp *= drag_vel;
    velocity += temp;
    
}







namespace game{


    
    int default_bullet( game::Tank& shooter, game::Tank& other, Vector2& pos, double time_speed ){
        pos = { .x=shooter.pos, .y=0 };
        pos.add_angle( shooter.dir, consts::tank_radius + 0.1 );
        Vector2 vel{ 0 };
        vel.add_angle( shooter.dir, consts::default_bullet_velocity );

        Vector2 shooter_pos{ shooter.pos, 0 }, other_pos{ other.pos, 0 };
        auto tp = std::chrono::high_resolution_clock::now();
        double last_time_printed = 0;
        while( pos.y>0 && Vector2::distance(pos,other_pos)>consts::tank_radius && Vector2::distance(pos,shooter_pos)>consts::tank_radius ){
            double delta_time;{
                auto now = std::chrono::high_resolution_clock::now();
                delta_time = std::chrono::duration<double>( now - tp ).count();
                tp = now;
            }

            move_bullet( pos, vel, delta_time*time_speed, consts::default_bullet_mass, consts::default_bullet_drag, consts::default_bullet_refarea );

            last_time_printed += delta_time*time_speed;
            if( last_time_printed >= consts::print_delay ){
                last_time_printed = 0.0;
                std::cout << "\rx: " << pos.x << " y: " << pos.y << "      " << std::flush;
            }
        }

        
        std::cout << std::endl;

        double damage = sqrt( vel.x*vel.x + vel.y*vel.y ); // temperary contains the velocity
        damage = 0.5 * consts::default_bullet_mass * damage*damage;
        damage = consts::default_bullet_damage * damage / consts::default_bullet_max_energy;

        int o = 0;
        if( Vector2::distance( pos, other_pos ) < consts::tank_radius ){
            other.health -= damage;
            o += 1;
        }

        if(Vector2::distance( pos, shooter_pos ) < consts::tank_radius){
            shooter.health -= damage;
            o += 2;
        }

        ui::get_printer() << "becsapódás helye x: " << pos.x << "  y: " << pos.y << ui::Printer::endl;

        return o;

    }

    int mortar_bullet( game::Tank& shooter, game::Tank& other, Vector2& pos, double time_speed ){
        pos = { .x=shooter.pos, .y=0 };
        pos.add_angle( shooter.dir, consts::tank_radius + 0.1 );
        Vector2 vel{ 0 };
        vel.add_angle( shooter.dir, consts::mortar_bullet_velocity );


        auto tp = std::chrono::high_resolution_clock::now();
        double last_time_printed = 0;
        while( pos.y>0 ){
            double delta_time;{
                auto now = std::chrono::high_resolution_clock::now();
                delta_time = std::chrono::duration<double>( now - tp ).count();
                tp = now;
            }

            move_bullet( pos, vel, delta_time*time_speed, consts::mortar_bullet_mass, consts::mortar_bullet_drag, consts::mortar_bullet_refarea );

            last_time_printed += delta_time*time_speed;
            if( last_time_printed >= consts::print_delay ){
                last_time_printed = 0.0;
                std::cout << "\rx: " << pos.x << " y: " << pos.y << "      " << std::flush;
            }
        }

        
        std::cout << std::endl;


        int o = 0;
        double other_dist = Vector2::distance( pos, {other.pos, 0} );
        double shooter_dist = Vector2::distance( pos, {shooter.pos, 0} );

        if( other_dist < consts::mortar_bullet_shrapnel_radius ){
            double dist_lambda = 1.0 - (other_dist / consts::mortar_bullet_shrapnel_radius);
            other.health -= dist_lambda*dist_lambda * consts::mortar_bullet_shrapnel_damage;
            
            if( other_dist < consts::mortar_bullet_exp_radius ){
                other.health -= consts::mortar_bullet_exp_damage;
            }

            o += 1;
        }

        if( shooter_dist < consts::mortar_bullet_shrapnel_radius ){
            double dist_lambda = 1.0 - (shooter_dist / consts::mortar_bullet_shrapnel_radius);
            shooter.health -= dist_lambda*dist_lambda * consts::mortar_bullet_shrapnel_damage;
            
            if( shooter_dist < consts::mortar_bullet_exp_radius ){
                shooter.health -= consts::mortar_bullet_exp_damage;
            }

            o += 2;
        }




        ui::get_printer() << "becsapódás helye x: " << pos.x << "  y: " << pos.y << ui::Printer::endl;

        return o;

    }
    
    int rocket_bullet( game::Tank& shooter, game::Tank& other, Vector2& pos, double time_speed ){
        pos = { .x=shooter.pos, .y=0 };
        pos.add_angle( shooter.dir, consts::tank_radius + 0.1 );
        Vector2 vel{ 0 };
        vel.add_angle( shooter.dir, consts::rocket_bullet_velocity );


        auto tp = std::chrono::high_resolution_clock::now();
        double last_time_printed = 0;
        double fuel_left = consts::rocket_bullet_fuel_amount;
        while( pos.y>0 ){
            double delta_time;{
                auto now = std::chrono::high_resolution_clock::now();
                delta_time = std::chrono::duration<double>( now - tp ).count();
                tp = now;
            }


            double thrust = (fuel_left > 0) ? consts::rocket_bullet_rocket_thrust : 0.0;
            move_rocket( pos, vel, delta_time*time_speed, consts::rocket_bullet_mass, consts::rocket_bullet_drag, consts::rocket_bullet_refarea, thrust );

            last_time_printed += delta_time*time_speed;
            if( last_time_printed >= consts::print_delay ){
                last_time_printed = 0.0;
                std::cout << "\rx: " << pos.x << " y: " << pos.y << "      " << std::flush;
            }

            fuel_left -= delta_time*time_speed;
        }

        
        std::cout << std::endl;


        int o = 0;
        double other_dist = Vector2::distance( pos, {other.pos, 0} );
        double shooter_dist = Vector2::distance( pos, {shooter.pos, 0} );

        if( other_dist < consts::rocket_bullet_shrapnel_radius ){
            double dist_lambda = 1.0 - (other_dist / consts::rocket_bullet_shrapnel_radius);
            other.health -= dist_lambda*dist_lambda * consts::rocket_bullet_shrapnel_damage;
            
            if( other_dist < consts::rocket_bullet_exp_radius ){
                other.health -= consts::rocket_bullet_exp_damage;
            }

            o += 1;
        }

        if( shooter_dist < consts::rocket_bullet_shrapnel_radius ){
            double dist_lambda = 1.0 - (shooter_dist / consts::rocket_bullet_shrapnel_radius);
            shooter.health -= dist_lambda*dist_lambda * consts::rocket_bullet_shrapnel_damage;
            
            if( shooter_dist < consts::rocket_bullet_exp_radius ){
                shooter.health -= consts::rocket_bullet_exp_damage;
            }

            o += 2;
        }




        ui::get_printer() << "becsapódás helye x: " << pos.x << "  y: " << pos.y << ui::Printer::endl;

        return o;

    }

    

    constexpr double clac_res = 1.0;
    constexpr double calc_delta_time = 0.01;
    std::vector<game::Vector2> calc_default(){
        std::vector<game::Vector2> out;

        for( double dir=clac_res/10;  dir<45.0; dir+=clac_res/10 ){
            Vector2 pos{0,0};
            Vector2 vel{0};
            vel.add_angle( dir*consts::deg2rad, consts::default_bullet_velocity );

            while( pos.y>=0 ){
                move_bullet( pos, vel, calc_delta_time, consts::default_bullet_mass, consts::default_bullet_drag, consts::default_bullet_refarea );
            }

            std::cout << "alap lövedék " << dir << " szöge kiszámolva táv=" << pos.x << std::endl;
            out.push_back( { .x=pos.x, .y=dir*consts::deg2rad } );
        }

        return out;
    }

    std::vector<game::Vector2> calc_mortar(){
        std::vector<game::Vector2> out;

        for( double dir=clac_res;  dir<90.0; dir+=clac_res ){
            Vector2 pos{0,0};
            Vector2 vel{0,0};
            vel.add_angle( dir*consts::deg2rad, consts::mortar_bullet_velocity );

            while( pos.y>=0 ){
                move_bullet( pos, vel, calc_delta_time, consts::mortar_bullet_mass, consts::mortar_bullet_drag, consts::mortar_bullet_refarea );
            }

            std::cout << "mortár lövedék " << dir << " szöge kiszámolva táv=" << pos.x << std::endl;
            out.push_back( { .x=pos.x, .y=dir*consts::deg2rad } );
        }

        return out;
    }

    std::vector<game::Vector2> calc_rocket(){
        
        std::vector<game::Vector2> out;

        for( double dir=clac_res/10;  dir<90.0; dir+=clac_res/10 ){
            Vector2 pos{0,0};
            Vector2 vel{0,0};
            vel.add_angle( dir*consts::deg2rad, consts::rocket_bullet_velocity );
            
            double rocket_fuel = consts::rocket_bullet_fuel_amount;

            while( pos.y>=0 ){
                double thrust = 0.0;
                if( rocket_fuel>0.0 ){
                    thrust = consts::rocket_bullet_rocket_thrust;
                    rocket_fuel -= calc_delta_time;
                }
                
                move_rocket( pos, vel, calc_delta_time, consts::rocket_bullet_mass, consts::rocket_bullet_drag, consts::rocket_bullet_refarea, thrust );
            }

            std::cout << "rakéta " << dir << " szöge kiszámolva táv=" << pos.x << std::endl;
            out.push_back( { .x=pos.x, .y=dir*consts::deg2rad } );
        }

        return out;
    }


}
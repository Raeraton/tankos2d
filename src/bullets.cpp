#include "bullets.h"
#include "consts.h"
#include "formulas.h"
#include "ui.hpp"

#include <cmath>
#include <chrono>
#include <fstream>


struct Vector2{
    double x;
    double y;

    void add_angle( double dir, double len ){
        x += len * cos( dir );
        y += len * sin( dir );
    }

    Vector2& operator+=( const Vector2& oth ){
        x += oth.x;
        y += oth.y;

        return *this;
    }

    Vector2 operator+( Vector2 oth ){
        oth += *this;
        return oth;
    }

    Vector2& operator*=( double lambda ){
        x *= lambda;
        y *= lambda;

        return *this;
    }

    Vector2 operator*( double lambda ){
        Vector2 o = *this;
        o.x *= lambda;
        o.y *= lambda;

        return o;
    }

    static double distance( const Vector2& v1, const Vector2& v2 ){
        auto dx = v1.x - v2.x;
        auto dy = v1.y - v2.y;
        return sqrt( dx*dx + dy*dy );
    }

};


void move_bullet( Vector2& pos, Vector2& velocity, double delta_time, double mass, double drag_c, double reference_area ){
    // update pos
    pos += velocity * delta_time;
    
    // update vel
    velocity.y -=  grav_value( pos.y ) * delta_time;

    double vel = sqrt( velocity.x*velocity.x + velocity.y*velocity.y );

    double drag_vel = drag_force( pos.y, drag_c, reference_area, vel ) / mass * delta_time;
    Vector2 temp = velocity;
    temp *= -1.0/vel;
    temp *= drag_vel;

    velocity += temp;
    
}

void move_rocket( Vector2& pos, Vector2& velocity, double delta_time, double mass, double drag_c, double reference_area, double thrust ){
    // update pos
    pos += velocity * delta_time;
    
    // update vel
    velocity.y -=  grav_value( pos.y ) * delta_time;

    
    double vel = sqrt( velocity.x*velocity.x + velocity.y*velocity.y );

    double rocket_asc = thrust / mass * delta_time;
    Vector2 temp = velocity;
    temp *= 1.0/vel;
    velocity += temp * rocket_asc;

    double drag_vel = drag_force( pos.y, drag_c, reference_area, vel ) / mass * delta_time;
    temp = velocity;
    temp *= -1.0/vel;
    temp *= drag_vel;
    velocity += temp;
    
}


namespace game::bullets{


    Bullet get_bullet( int weapon_type ){

        if( weapon_type == 0 ) return default_bullet;
        if( weapon_type == 1 ) return mortar_bullet;
        if( weapon_type == 2 ) return rocket_bullet;

        return nullptr;

    }


    /// graph
    size_t bc = 1;

    int default_bullet( Tank& shooter, Tank& other ){
        Vector2 pos{ .x=shooter.pos, .y=0 };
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

            move_bullet( pos, vel, delta_time, consts::default_bullet_mass, consts::default_bullet_drag, 0.02544690049 );

            last_time_printed += delta_time;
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

    int mortar_bullet( Tank& shooter, Tank& other ){
        Vector2 pos{ .x=shooter.pos, .y=0 };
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

            move_bullet( pos, vel, delta_time, consts::mortar_bullet_mass, consts::mortar_bullet_drag, 0.04523893421 );

            last_time_printed += delta_time;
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
    
    int rocket_bullet( Tank& shooter, Tank& other ){
        Vector2 pos{ .x=shooter.pos, .y=0 };
        pos.add_angle( shooter.dir, consts::tank_radius + 0.1 );
        Vector2 vel{ 0 };
        vel.add_angle( shooter.dir, consts::rocket_bullet_velocity );


        auto tp = std::chrono::high_resolution_clock::now();
        double last_time_printed = 0;
        while( pos.y>0 ){
            double delta_time;{
                auto now = std::chrono::high_resolution_clock::now();
                delta_time = std::chrono::duration<double>( now - tp ).count();
                tp = now;
            }

            move_rocket( pos, vel, delta_time, consts::rocket_bullet_mass, consts::rocket_bullet_drag, 0.04523893421, consts::rocket_bullet_rocket_thrust );

            last_time_printed += delta_time;
            if( last_time_printed >= consts::print_delay ){
                last_time_printed = 0.0;
                std::cout << "\rx: " << pos.x << " y: " << pos.y << "      " << std::flush;
            }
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


}
#ifndef BULLETS_H
#define BULLETS_H

#include <string>
#include <vector>
#include <cmath>

namespace game{
    
    struct Tank;
    struct Vector2;
    

    // pos is an output
    int default_bullet( game::Tank& shooter, game::Tank& other, Vector2& pos, double time_speed );
    int mortar_bullet( game::Tank& shooter, game::Tank& other, Vector2& pos, double time_speed );
    int rocket_bullet( game::Tank& shooter, game::Tank& other, Vector2& pos, double time_speed );

        
    std::vector<game::Vector2> calc_default();
    std::vector<game::Vector2> calc_mortar();
    std::vector<game::Vector2> calc_rocket();


    struct Weapon{
        std::string name;
        unsigned short amount;
        int (*run)( Tank& shooter, Tank& other, Vector2&, double);
    };


    struct Tank{
        double pos;
        double dir;
        double health;

        double fuel;
        
        std::vector<Weapon> weapons;


        static Tank create( double pos, double dir ){
            Tank o;
            o.pos = pos;
            o.dir = dir;
            o.health = 100;
            o.fuel = 100;
            
            o.weapons = {
                Weapon{.name="Alap", .amount=(unsigned short)-1, .run=default_bullet},
                Weapon{.name="Mortár", .amount=25, .run=mortar_bullet},
                Weapon{.name="Rakéta", .amount=25, .run=rocket_bullet}
            };

            return o;
        }

    };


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


}

#endif
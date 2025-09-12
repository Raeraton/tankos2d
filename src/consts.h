#ifndef CONSTS_H
#define CONSTS_H

namespace consts{

    // game
    constexpr double deg2rad = 0.0174532925;
    constexpr double rad2deg = 57.2957795;
    constexpr double print_delay = 0.1;

    // enviroment
    constexpr double temperature = 273.15 + 20;
    constexpr double grav_const = 9.81;
    constexpr double presure_at_sea_level = 1.225;

    // stats
    constexpr double fuel_cons = 1.1 / 1000.0;  // L/m
    constexpr double tank_radius = 2.0;

    // 90mm T15E2
    constexpr double default_bullet_velocity = 1140; // m/s
    constexpr double default_bullet_mass = 10.6;  // kg
    constexpr double default_bullet_drag = 0.31;
    constexpr double default_bullet_damage = 100;
    constexpr double default_bullet_max_energy = 0.5 * default_bullet_mass * default_bullet_velocity*default_bullet_velocity;
    constexpr double default_bullet_refarea = 0.02544690049;

    // HE M-44
    constexpr double mortar_bullet_velocity = 331; // m/s
    constexpr double mortar_bullet_mass = 12.6;  // kg
    constexpr double mortar_bullet_drag = 0.4;
    constexpr double mortar_bullet_exp_damage = 25;
    constexpr double mortar_bullet_exp_radius = 15;
    constexpr double mortar_bullet_shrapnel_damage = 50;
    constexpr double mortar_bullet_shrapnel_radius = 50;
    constexpr double mortar_bullet_refarea = 0.04523893421;

    // BM-13       0.05473911039
    constexpr double rocket_bullet_velocity = 70; // m/s
    constexpr double rocket_bullet_mass = 42;  // kg
    constexpr double rocket_bullet_drag = 0.2;
    constexpr double rocket_bullet_rocket_thrust = 2833.085;
    constexpr double rocket_bullet_fuel_amount = 30; // sec
    constexpr double rocket_bullet_exp_damage = 25;
    constexpr double rocket_bullet_exp_radius = 10;
    constexpr double rocket_bullet_shrapnel_damage = 50;
    constexpr double rocket_bullet_shrapnel_radius = 100;
    constexpr double rocket_bullet_refarea = 0.05473911039;

}

#endif
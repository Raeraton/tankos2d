#include <cstdlib>
#include <limits>

#include "ui.hpp"



void ___clrscrn(){

    system( "cls" );
    system( "clear" );

}


static ui::Printer printer;
namespace ui{

    Printer& get_printer(){
        return printer;
    }

    char Printer::endl = '\n';

    void Printer::clear(){
        ___clrscrn();
        for( auto& temp : lines ){
            std::cout << temp;
        }
        std::cout << act_line.str() << std::flush;
    }

    void Printer::clear_all(){
        act_line = std::stringstream();
        lines = std::vector<std::string>();
        ___clrscrn();
    }


    size_t menu( const std::string& header, const std::vector<std::string>& options ){

        size_t out;

        bool run = true;
        while( run ){
            std::cout << header << '\n';
            for( size_t i=0;  i<options.size();  ++i ){
                std::cout << "\t" << i+1 << ".\t" << options[i] << "\n";
            }

            out = input<size_t>( "Ird be a sor számát: " );
            if( --out < options.size() ) run = false;
        }

        return out;

    }

    std::string input_line( const std::string& header ){
        std::cout << header << std::flush;
        std::string out;
        std::getline( std::cin, out );
        std::cin.clear();
        std::cin.ignore(INT64_MAX, '\n');
        return out;
    }

}
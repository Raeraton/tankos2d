#ifndef UI_HPP
#define UI_HPP

#include <string>
#include <vector>
#include <iostream>
#include <sstream>

#include <cstdint>

namespace ui{

    
    class Printer {
        std::vector<std::string> lines;
        std::stringstream act_line;

    public:
        static char endl;

        template<typename T>
        Printer& operator<<( const T& inp ){
            
            act_line << inp;
            std::cout << inp;

            if( (void*)&inp == (void*)&endl ){
                lines.push_back( act_line.str() );
                act_line = std::stringstream();
            }

            return *this;
        }

        void clear();       /// clear every temperary line (writen with std::cout)
        void clear_all();   /// clear everithing

    };

    Printer& get_printer();


    size_t menu( const std::string& header, const std::vector<std::string>& options );

    template<typename T> T input( const std::string& header ){
        std::cout << header << std::flush;
        T out;
        std::cin >> out;
        std::cin.clear();
        std::cin.ignore(INT64_MAX, '\n');
        return out;
    }
    std::string input_line( const std::string& header );


}


#endif
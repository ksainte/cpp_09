#include "./BitcoinExchange.hpp"
#include <string>
#include <map>
#include <iostream>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

int main(int argc, char **argv)
{
    try
    {
        if(argc < 2)
            throw std::invalid_argument ("could not open file!");
        if (argc > 2)
            throw std::invalid_argument ("too many arguments");
        BitcoinExchange  btcX;
        btcX.handleFile(argv[1]);
    }
    catch(const std::exception& e)
    {
        std::cerr << "Error : " << e.what() << "\n";
    }
}

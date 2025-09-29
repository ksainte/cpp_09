#include "RPN.hpp"

int main(int argc, char **argv)
{
    try
    {
        if(argc != 2)
            throw std::invalid_argument ("There must be 2 arguments!");
        RPN  rpn;
        rpn.handleRpn(argv[1]);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << "\n";
    }
}
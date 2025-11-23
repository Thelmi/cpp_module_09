#include <iostream>
#include "RPN.hpp"

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    
    try
    {
        RPN rpn;
        double result = rpn.calculate(argv[1]);
        std::cout << result << std::endl;
    }
    catch (...)
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    
    return 0;
}

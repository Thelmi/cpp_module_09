#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN& other) : _stack(other._stack) {}

RPN& RPN::operator=(const RPN& other)
{
    if (this != &other)
    {
        _stack = other._stack;
    }
    return *this;
}

RPN::~RPN() {}

bool RPN::isOperator(const std::string& token) const
{
    return (token == "+" || token == "-" || token == "*" || token == "/");
}

bool RPN::isNumber(const std::string& token) const
{
    if (token.empty())
        return false;
    
    std::size_t start = 0;
    if (token[0] == '-' || token[0] == '+')
        start = 1;
    
    if (start >= token.length())
        return false;
    
    for (std::size_t i = start; i < token.length(); i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(token[i])))
            return false;
    }
    return true;
}

void RPN::executeOperation(const std::string& op)
{
    if (_stack.size() < 2)
        throw std::runtime_error("Error");
    
    double b = _stack.top();
    _stack.pop();
    double a = _stack.top();
    _stack.pop();
    
    double result = 0.0;
    
    if (op == "+")
        result = a + b;
    else if (op == "-")
        result = a - b;
    else if (op == "*")
        result = a * b;
    else if (op == "/")
    {
        if (b == 0.0)
            throw std::runtime_error("Error");
        result = a / b;
    }
    else
    {
        throw std::runtime_error("Error");
    }
    
    _stack.push(result);
}

double RPN::calculate(const std::string& expression)
{
    std::istringstream iss(expression);
    std::string token;
    
    while (iss >> token)
    {
        if (isNumber(token))
        {
            int num = std::atoi(token.c_str());

            if (num <= -10 || num >= 10)
                throw std::runtime_error("Error");
            
            _stack.push(static_cast<double>(num));
        }
        else if (isOperator(token))
        {
            executeOperation(token);
        }
        else
        {
            throw std::runtime_error("Error");
        }
    }
    
    if (_stack.size() != 1)
        throw std::runtime_error("Error");
    
    return _stack.top();
}

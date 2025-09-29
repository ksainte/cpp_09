#include "RPN.hpp"
#include <string.h>
#include <cstdlib>

RPN::RPN(){}

RPN::~RPN(){}

RPN &RPN::operator=(const RPN &src)
{
    std::cout << "Assignment Operator called\n";
	if (this != &src)
	{
        if (stack.size() == 1)
		    stack.pop();
        stack = src.stack;
	}
	return *this;
}

int isOpcode(char token)
{
    int i;
    const char *opcodes =  "+-/*";
    i = 0;
    while (opcodes[i])
    {
        if (opcodes[i] == token)
            return 1;
        i++;
    }
    return 0;
}

void RPN::rpnMerge(char opcode)
{
    int operand2;
    int operand1;

    operand2 = stack.top();
    stack.pop();
    operand1 = stack.top();
    stack.pop();
    if (opcode == '+')
        stack.push(operand1 + operand2);
    else if (opcode == '-')
        stack.push(operand1 - operand2);
    else if (opcode == '*')
        stack.push(operand1 * operand2);
    else
    {
        if (operand2 == 0)
            throw std::invalid_argument ("Error");
        stack.push(operand1 / operand2);
    }
}

void RPN::handleRpn(char *suite)
{
    const char * separator = " ";

    char *token = strtok(suite, separator);
    while (token != NULL) 
    {
        if (strlen(token) > 1 || (!isdigit(token[0]) && !isOpcode(token[0])))
            throw std::invalid_argument ("Error");
        if (isdigit(token[0]))
            stack.push(atoi(&token[0]));
        else if (stack.size() > 1)//is an opcode
            rpnMerge(token[0]);
        else
            throw std::invalid_argument ("Error");
        token = strtok ( NULL, separator );
    }
    if (stack.size() == 1)
        std::cout << stack.top() << "\n";
    else
        throw std::invalid_argument ("Error");
}

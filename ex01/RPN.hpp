#pragma once
#include <iostream>
#include <string>
#include <stack>
#include <list>

class RPN
{
    private:
        std::stack<int, std::list<int> > stack;
    public:
        RPN();
        ~RPN();
        RPN &operator=(const RPN &src);
        void handleRpn(char *suite);
        void rpnMerge(char token);
};

//theory:
//https://pmt.physicsandmathstutor.com/download/Computer-Science/A-level/Notes/AQA/03-Fundamentals-of-Algorithms/Intermediate/3.3.%20Reverse%20Polish%20-%20Intermediate.pdf
// RPN(RPN &src); since stack's copy const will handle it!
//but with assign operator must clear stack fist
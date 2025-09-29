#include "PmergeMe.hpp"

PmergeMe::PmergeMe():_currRecPairSize(1), _prevJacobsthalNbr(jacobsthalNbrFormula(1)), _NbrsInserted(0) {}

PmergeMe::~PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe& src) 
{ 
    _currRecPairSize = src._currRecPairSize;
    _prevJacobsthalNbr = src._prevJacobsthalNbr;
    _NbrsInserted = src._NbrsInserted;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& src)
{
    if (this != &src)
    {
        _currRecPairSize = src._currRecPairSize;
        _prevJacobsthalNbr = src._prevJacobsthalNbr;
        _NbrsInserted = src._NbrsInserted;   
    }
    return *this;
}

//*1
long PmergeMe::jacobsthalNbrFormula(long n) 
{ 
    return round((pow(2, n + 1) + pow(-1, n)) / 3); 
}

/*1 Gives an index of the nth Jacobsthal number, starting from 1.
 * round((pow(2, n) + pow(-1, n - 1)) / 3) means that it starts from 0.*/
#pragma once
#include <cmath>
#include <climits>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <set>
#include <algorithm>
#include <deque>
#include <vector>

class PmergeMe
{
  public:

    PmergeMe();
    PmergeMe(const PmergeMe& src);
    PmergeMe& operator=(const PmergeMe& src);
    ~PmergeMe();

    long jacobsthalNbrFormula(long n);

    template <typename T> 
    void runFordJohnsonAlgo(T  &container);
    
  private:

    int _currRecPairSize;

    int _prevJacobsthalNbr;

    int _NbrsInserted;

    template <typename T> 
    void mergeInsertSort(T& container);

    template <typename T>
    void pairwiseCompareAndSwap(T& container, int _currRecPairSize, int nbrOfPairs, bool arePairsOdd, typename T::iterator& end);

    template <typename T> 
    void swapPair(T it);

    template <typename T>
    void insertJacobsthalBlock(std::vector<typename T::iterator>& mainChain, std::vector<typename T::iterator>& pendChain, int currentJacobsthal, int jacobsthalRange);
    
    template <typename T>
    void jacobsthalNbrInsertion(std::vector<typename T::iterator>& main, std::vector<typename T::iterator>& pend);

    template <typename T>
    void reverseInsertion(std::vector<typename T::iterator>& main,std::vector<typename T::iterator>& pend, bool arePairsOdd);

    template <typename T>
    void copyBackToContainer(T& container, const std::vector<typename T::iterator>& main, int _currRecPairSize);
};

template <typename T> 
bool isContainerSorted(const T& container)
{
    if (container.size() == 1)
        return true;
    typename T::const_iterator end = container.end();
    std::advance(end, -1);
    for (typename T::const_iterator it = container.begin(); it != end; it++)
    {
        typename T::const_iterator next = it;
        std::advance(next, 1);
        if (*it > *next)
            return false;
    }
    return true;
}


template <typename T> 
void PmergeMe::runFordJohnsonAlgo(T  &container)
{
    _currRecPairSize = 1;
    _prevJacobsthalNbr = jacobsthalNbrFormula(1);
    _NbrsInserted = 0;
    mergeInsertSort(container);
}

template <typename T> 
bool compareElements(T lv, T rv) 
{
    if (*lv < *rv)
        return true;
    return false;
}

template <typename T> 
T advanceIt(T it, int steps)
{
    std::advance(it, steps);
    return it;
}

template <typename T> 
void PmergeMe::swapPair(T it)
{
    T beg = advanceIt(it, -_currRecPairSize + 1);
    T fin = advanceIt(beg, _currRecPairSize);
    while (beg != fin)
    {
        std::iter_swap(beg, advanceIt(beg, _currRecPairSize));
        beg++;
    }
}
//init main with b1, a1
template <typename T> 
std::vector<typename T::iterator> fillMain(T& container, int _currRecPairSize)
{

    std::vector<typename T::iterator> main;

    main.insert(main.end(), advanceIt(container.begin(), _currRecPairSize - 1));
    main.insert(main.end(), advanceIt(container.begin(), _currRecPairSize * 2 - 1));

    return main;
}

//add up to main the rest of a's
//and b's to pend, starting from b2
template <typename T> 
std::vector<typename T::iterator> fillPend(std::vector<typename T::iterator> &main, T& container, int _currRecPairSize, bool arePairsOdd, typename T::iterator end, int nbrOfPairs)
{

    std::vector<typename T::iterator> pend;

    for (int i = 4; i <= nbrOfPairs; i += 2)
    {
        pend.insert(pend.end(), advanceIt(container.begin(), _currRecPairSize * (i - 1) - 1));
        main.insert(main.end(), advanceIt(container.begin(), _currRecPairSize * i - 1));
    }

    if (arePairsOdd)
    {
        pend.insert(pend.end(), advanceIt(end, _currRecPairSize - 1));
    }

    return pend;
}

template <typename T>
void PmergeMe::insertJacobsthalBlock(std::vector<typename T::iterator>& mainChain, std::vector<typename T::iterator>& pendChain, int currentJacobsthal, int jacobsthalRange)
{
    typedef typename T::iterator Iterator;
    int boundaryOffset = 0;
    int loopCount = jacobsthalRange;

    //current element for insertion from the pend, dictated by the current JS number
    typename std::vector<Iterator>::iterator pendIterator =
        advanceIt(pendChain.begin(), jacobsthalRange - 1);
    //bound element in the main to the current pend element in the pend, we know that bx < ax, ie if b3, we search till a2 included! 
    typename std::vector<Iterator>::iterator boundIterator =
        advanceIt(mainChain.begin(), currentJacobsthal + _NbrsInserted);

    while (loopCount > 0)
    {
        //compare pend element last number(biggest) with the ones in main up until bound! such that main < pend!
        //find insertion position in main and insert pend to it!
        //upper bound = Returns an iterator pointing to the first element in the range [first,last) which compares greater than val.
        typename std::vector<Iterator>::iterator insertPosition =
            std::upper_bound(mainChain.begin(), boundIterator, *pendIterator, compareElements<Iterator>);
        //since we want to insert beneath its upperbound!
        typename std::vector<Iterator>::iterator insertedAt = mainChain.insert(insertPosition, *pendIterator);

        --loopCount;
        pendIterator = pendChain.erase(pendIterator);//withdraw pend element from its chain
        std::advance(pendIterator, -1);

        //offset is used when insertion is done where the current bound is, we offset such that 
        //for next insertion of the pend the bound is untouched 
        boundaryOffset += (insertedAt - mainChain.begin()) == currentJacobsthal + _NbrsInserted;
        boundIterator = advanceIt(mainChain.begin(), currentJacobsthal + _NbrsInserted - boundaryOffset);
    }
}

//*1
//if JS is 3, we insert 2 elements (3 - 1), b3, b2.
//if JS is 5, we insert 2 elements (5 - 3), b5, b4.
//if JS is 11 we insert 6 elements (11 - 5), b11, b10, b9, b8, b7, b6.
template <typename T>
void PmergeMe::jacobsthalNbrInsertion(std::vector<typename T::iterator>& mainChain, std::vector<typename T::iterator>& pendChain)
{

    for (int iteration = 2;; ++iteration)
    {
        int currentJacobsthal = jacobsthalNbrFormula(iteration);
        int jacobsthalRange = currentJacobsthal - _prevJacobsthalNbr;//*1

        //imagine pend = b4, b5, b6; b4 and b5 are inserted and b6 is left ie 2 > 1 -> the last element is sorted in reverse order
        if (jacobsthalRange > static_cast<int>(pendChain.size()))
            break;

        insertJacobsthalBlock<T>(mainChain, pendChain, currentJacobsthal, jacobsthalRange);

        _prevJacobsthalNbr = currentJacobsthal;
        _NbrsInserted += jacobsthalRange;
    }
}

//insertion of remaining pend elements into main from pend's AND still respecting the bound criteria bx < ax!
template <typename T>
void PmergeMe::reverseInsertion(std::vector<typename T::iterator>& mainChain, std::vector<typename T::iterator>& pendChain, bool hasOdd)
{
    typedef typename T::iterator Iterator;

    for (ssize_t index = static_cast<ssize_t>(pendChain.size()) - 1; index >= 0; --index)
    {
        typename std::vector<Iterator>::iterator pendIterator = advanceIt(pendChain.begin(), index);
        typename std::vector<Iterator>::iterator boundIterator =
            advanceIt(mainChain.begin(), mainChain.size() - pendChain.size() + index + (hasOdd ? 1 : 0));
        //search the insert position in main with upperbound and insert beneath it!
        typename std::vector<Iterator>::iterator insertPos =
            std::upper_bound(mainChain.begin(), boundIterator, *pendIterator, compareElements<Iterator>);
        mainChain.insert(insertPos, *pendIterator);
    }
}

//copy from sorted mainChain back to container
template <typename T>
void PmergeMe::copyBackToContainer(T& container, const std::vector<typename T::iterator>& mainChain, int currentRecPairSize)
{
    typedef typename T::iterator Iterator;

    std::vector<int> tempCopy;
    tempCopy.reserve(container.size());

    typename std::vector<typename T::iterator>::const_iterator mainIt;
    for (mainIt = mainChain.begin(); mainIt != mainChain.end(); ++mainIt)
    {
        for (int offset = 0; offset < currentRecPairSize; ++offset)
        {
            Iterator pairStart = *mainIt;
            std::advance(pairStart, -currentRecPairSize + offset + 1);
            tempCopy.insert(tempCopy.end(), *pairStart);
        }
    }

    Iterator containerIt = container.begin();
    std::vector<int>::iterator copyIt = tempCopy.begin();
    while (copyIt != tempCopy.end())
    {
        *containerIt = *copyIt;
        ++containerIt;
        ++copyIt;
    }
}

//when comparing pairs(2 elements), we compare the last number of each element, if left element is greater than right, swap them
template <typename T>
void PmergeMe::pairwiseCompareAndSwap(T& container, int currentRecPairSize, int totalPairUnits, bool hasOdd, typename T::iterator& endIterator)
{
    typedef typename T::iterator Iterator;

    Iterator beginIt = container.begin();
    Iterator lastIt = advanceIt(container.begin(), currentRecPairSize * totalPairUnits);
    endIterator = advanceIt(lastIt, -(hasOdd ? currentRecPairSize : 0));

    int step = 2 * currentRecPairSize;
    for (Iterator iter = beginIt; iter != endIterator; std::advance(iter, step))
    {
        Iterator firstPairIt = advanceIt(iter, currentRecPairSize - 1);
        Iterator secondPairIt = advanceIt(iter, currentRecPairSize * 2 - 1);
        if (*secondPairIt < *firstPairIt)
            swapPair(firstPairIt);
    }
}


template <typename T> 
void PmergeMe::mergeInsertSort(T& container)
{

    int nbrOfPairs;
    bool arePairsOdd;
    typename T::iterator end;
    std::vector<typename T::iterator> main;
    std::vector<typename T::iterator> pend;

    nbrOfPairs = container.size() / _currRecPairSize;//1
    if (nbrOfPairs < 2)
        return;

    arePairsOdd = nbrOfPairs % 2 == 1;//if odd, ignore, will be added up to pend later

    pairwiseCompareAndSwap(container, _currRecPairSize, nbrOfPairs, arePairsOdd, end);//2

    _currRecPairSize = _currRecPairSize * 2;
    mergeInsertSort(container);//3
    _currRecPairSize = _currRecPairSize / 2;

    main = fillMain(container, _currRecPairSize);
    pend = fillPend(main, container, _currRecPairSize, arePairsOdd, end, nbrOfPairs);//4

    jacobsthalNbrInsertion<T>(main, pend);//5

    reverseInsertion<T>(main, pend, arePairsOdd);

    copyBackToContainer(container, main, _currRecPairSize);
}

//Merge-insertion sort performs the following steps, on an input X elements: Wikipedia

// 1/ Group the elements of X pairs of elements, arbitrarily, leaving one element unpaired if there is an odd number of elements.

// 2/ Perform ⌊ n / 2 ⌋ comparisons, one per pair, to determine the larger of the two elements in each pair.

// 3/ Recursively sort the ⌊ n / 2 ⌋ larger elements from each pair, creating a sorted sequence S  of ⌊ n / 2 ⌋ 
//of the input elements, in ascending order, using the merge-insertion sort.

// 4/ Insert at the start of S the element that was paired with the first and smallest element of S.

// 5/ Insert the remaining ⌈ n / 2 ⌉ − 1 elements of X ∖ S  into S , one at a time, with a specially chosen 
//insertion ordering described below. Use binary search in subsequences of S (as described below) to determine the position at 
//which each element should be inserted.

// 5.bis/ main is already a sorted sequence(last number) and pend is yet to be inserted into it
// we use the standard binary insertion algo to place our pend elements into the main BUT
// the order of insertion is dictated by the jacobsthal suite -> this optimization is what
// makes the Ford-Johnson algorithm differentiate from a standard binary insertion sort algo!

//vector vs deque
//std::vector stores all its elements contiguously in a single memory block.
//std::deque stores elements in multiple fixed-size blocks (chunks), linked together internally.
//like a linked list of memory adresses
//iterators comparisons, iteration, insertion, arithmetic involves
//memory jumps in deque whereas with vectors memory is linear->fast access
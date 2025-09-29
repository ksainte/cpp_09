#include "PmergeMe.hpp"

std::vector<int> fillVectorWithArgs(int argc, char** argv)
{
    std::vector<int> vec;
    
    vec.reserve(argc - 1);
    for (int i = 1; i < argc; i++)
    {
        vec.push_back(atoi(argv[i]));
    }
    return vec;
}

std::deque<int> fillDequeWithArgs(int argc, char** argv)
{
    std::deque<int> deq;
    for (int i = 1; i < argc; i++)
    {
        deq.push_back(atoi(argv[i]));
    }
    return deq;
}

std::string argsBefore(int argc, char** argv)
{
    std::string str("");
    str.reserve(argc + 1);
    str += "[";
    str += argv[1];
    for (int i = 2; argv[i]; i++)
    {
        str += " ";
        str += argv[i];
    }
    str += "]";
    return str;
}

std::string printArranged(std::vector<int>& vec)
{
    std::stringstream ss;
    ss << "[" << vec[0];
    for (size_t i = 1; i < vec.size(); i++)
    {
        ss << " " << vec[i];
    }
    ss << "]";
    return ss.str();
}

void checkArg(std::string arg)
{
    char* endptr;

    if (arg[0] == '-')
        throw std::invalid_argument ("only positive numbers allowed");
    long nbr = strtol(arg.c_str(), &endptr, 10);
    if (endptr == arg.c_str() || (*endptr != '\0'))
        throw std::invalid_argument ("only number args are allowed");
    if (nbr > INT_MAX)
        throw std::invalid_argument ("only int range args are allowed");
}

void validateArgs(int argc, char** argv)
{
    if (argc == 1)
        throw std::invalid_argument ("there should be at least 2 arguments");
    for (int i = 1; i < argc; i++)
    {
        checkArg(argv[i]);
    }
}

void checkForDuplicates(int argc, char** argv)
{
    for (int i = 1; i < argc; ++i)
    {
        for (int j = i + 1; j < argc; ++j)
        {
            if (std::string(argv[i]) == std::string(argv[j]))
            {
                throw std::invalid_argument("duplicate argument found: " + std::string(argv[i]));
            }
        }
    }
}

int main(int argc, char** argv)
{
    PmergeMe merge;

    try
    {
        validateArgs(argc, argv);

        checkForDuplicates(argc, argv);

        clock_t startVecTime = clock();
        std::vector<int> vec = fillVectorWithArgs(argc, argv);
        merge.runFordJohnsonAlgo(vec);
        clock_t endVecTime = clock();
        double timeElapsedVec = static_cast<double>(endVecTime - startVecTime) / CLOCKS_PER_SEC;

        clock_t startDecTime = clock();
        std::deque<int> deque = fillDequeWithArgs(argc, argv);
        merge.runFordJohnsonAlgo(deque);
        clock_t endDecTime = clock();
        double timeElapsedDeq = static_cast<double>(endDecTime - startDecTime) / CLOCKS_PER_SEC;

        if (!isContainerSorted(vec) || (int)vec.size() != (argc - 1))
            throw std::invalid_argument ("vector was not sorted properly");
        if (!isContainerSorted(deque) || (int)deque.size() != (argc - 1))
            throw std::invalid_argument ("deque was not sorted properly");

        std::cout << "Before: " << argsBefore(argc, argv) << "\n";
        std::cout << "After : " << printArranged(vec) << "\n";
        std::cout << "Time to process a range of " << vec.size()
                << " elements with std::vector: " << std::fixed << std::setprecision(7)
                << timeElapsedVec << "s\n";
        std::cout << "Time to process a range of " << vec.size()
                << " elements with std::deque:  " << std::fixed << std::setprecision(7)
                << timeElapsedDeq << "s\n";
    }
    catch(const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
    }
    return 0;
}
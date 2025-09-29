#include "./BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(): fileIsEmpty(true)
{
    std::cout << "MutantStack constructor called\n";
	std::ifstream data("data.csv");
	if (!data.is_open())
		throw std::ios_base::failure("cannot open data base");
	std::string line;
	getline(data, line);
	while (getline(data, line))
		fillData(line);
	data.close();
};

BitcoinExchange::~BitcoinExchange()
{
    std::cout << "MutantStack deconstructor called\n";
};

int checkKey(std::string key)
{
	const char *key_c = key.c_str();

	if (key.length() != 10 || key_c[4] != '-' || key_c[7] != '-')
		return 0;
	return 1;
}

void BitcoinExchange::fillData(std::string line)
{
	std::string key;
	std::stringstream ss(line);
    float	value;
	char * endPtr;
    std::string floatString;

    getline(ss, key, ',');
	if (!checkKey(key))
		return ;
    getline(ss, floatString, ' ');
	value = strtof(floatString.c_str(), &endPtr);
	if (endPtr == floatString.c_str()) 
		throw std::invalid_argument ("conversion from string to float failed");
    btcData.insert(std::pair<std::string, float>(key, value));
}

bool BitcoinExchange::isLeapYear(int year)
{
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        return true;
    else
        return false;
}

void BitcoinExchange::checkDate(int year, int month, int day)
{
    int daysInMonths[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	if (day < 1 || day > 31 || month < 1 || month > 12)
		throw std::invalid_argument ("invalid date");

	if (month == 2 && (isLeapYear(year)))
		daysInMonths[1] = 29;
	
	if (day > daysInMonths[month - 1])
		throw std::invalid_argument ("invalid date");
	
	if (year < 2009 || (year == 2009 && month == 1 && day < 2))
		throw std::invalid_argument ("min year is : (2009-01-02)");
}

void BitcoinExchange::checkValues(float value)
{
	if (value > 1000)
		throw std::invalid_argument ("too large number.");
	if (value < 0)
		throw std::invalid_argument ("not a positive number.");
}


//*1 Returns an iterator to the smallest number greater than or equal to val.
//*2 all the elements in the range are less than the given value, returns iterator to the end of the range.
//*3 all the elements in the range are greater than given value, returns iterator to the beginning of the range.
void BitcoinExchange::findlowerBoundDate(std::string date, float value)
{
	std::map<std::string, float>::iterator it;
	
	it = btcData.lower_bound(date);//*1
	if (it == btcData.end())//*2
	{
		it--;
		std::cout << date << " => " << std::setprecision(7) << value << " = " << std::setprecision(7) << value * (*it).second << "\n";
	}
	else if (it == btcData.begin() && ((*it).first).compare(date) != 0)//*3
		std::cerr << date << " => only upperbound data available!" << "\n";
	else
	{
        if (((*it).first).compare(date) != 0)
            it--;
		std::cout << date << " => " << std::setprecision(7) << value << " = " << std::setprecision(7) << value * (*it).second << "\n";
	}
}


void BitcoinExchange::checkAndPrepareLine(int year, int month, int day, float value, std::string &line)
{
    size_t position;

    try		
    {
        checkDate(year, month, day);
        checkValues(value);
        position = line.find(' ');
		line = line.substr(0, position);
		findlowerBoundDate(line, value);
    }
    catch(const std::exception& e)
    {
        std::cerr << "Error : " << e.what() << "\n";
    }
}

int BitcoinExchange::checkLineSyntax(std::string line)
{
	const char *lineCopy;

	lineCopy = line.c_str();

	if (fileIsEmpty)
		fileIsEmpty = false;
	//otherwise becomes double!
	if (lineCopy[line.length() -  1] == '.')
		return 0;
	if (line.length() < 14 || lineCopy[11] != '|')
		return 0;
	return 1;
}

//https://stackoverflow.com/questions/748014/do-i-need-to-manually-close-an-ifstream
void BitcoinExchange::handleFile(std::string fileName)
{
    int year;
	int month;
	int day;
    float value;
	int args = 0;
	int posn = 0;
	const char *lineCopy;

	std::string line;
	std::ifstream file(fileName.c_str());
	if (!file.is_open())
		throw std::ios_base::failure("cannot open file");
	getline(file, line);
	if (line.compare("date | value") != 0)
		throw std::invalid_argument("invalid data head line. Should be 'date | value'.");
    while (getline(file, line))
    {
		lineCopy = line.c_str();
		args = sscanf((line.c_str()), "%d-%d-%d | %f%n", &year, &month, &day, &value, &posn);
        if (checkLineSyntax(line) && args >= 4 && lineCopy[posn] == '\0')
			checkAndPrepareLine(year, month, day, value, line);
        else
            std::cout << "Error : bad input => " << line << "\n";
    }
	if (fileIsEmpty)
		throw std::runtime_error("file is empty");
	file.close();
}

void BitcoinExchange::printMap()
{
	std::map<std::string, float>::const_iterator it;
	for (it = btcData.begin(); it != btcData.end(); ++it)
	{
		std::cout << it->first << ", " << it->second << "\n";
	}
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &src)
{
    std::cout << "Copy constructor called\n";
	fileIsEmpty = src.fileIsEmpty;
	btcData = src.btcData;
};

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &src)
{
    std::cout << "Assignment Operator called\n";
	if (this != &src)
	{
		fileIsEmpty = src.fileIsEmpty;
		btcData = src.btcData;
	}
	return *this;
};
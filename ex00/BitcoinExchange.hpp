# pragma once
# include <fstream>
# include <iostream>
# include <map>
# include <string>
# include <sstream>
# include <cstdlib>
# include <iomanip>
# include <utility>      // std::pair


class BitcoinExchange
{
  private:
	std::map<std::string, float> btcData;
	bool fileIsEmpty;
  public:
	BitcoinExchange();
	void handleFile(std::string fileName);
	BitcoinExchange(const BitcoinExchange& src);
	BitcoinExchange& operator=(const BitcoinExchange& src);
	~BitcoinExchange();
	void fillData(std::string string);
	void checkValues(float value);
	void checkDate(int year, int month, int day);
	bool isLeapYear(int year);
	int checkLineSyntax(std::string line);
	void findlowerBoundDate(std::string line, float value);
	void checkAndPrepareLine(int year, int month, int day, float value, std::string &line);
	void printMap();
	void changeMap();
};
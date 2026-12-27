#include "BitcoinExchange.hpp"
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _rates(other._rates) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_rates = other._rates;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

// Accepts only YYYY-MM-DD, and only days that really exist
bool BitcoinExchange::isValidDate(const std::string &date)
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	for (std::size_t i = 0; i < date.size(); ++i)
	{
		if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12)
		return false;

	int  daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
	if (isLeapYear)
		daysInMonth[1] = 29;
	return day >= 1 && day <= daysInMonth[month - 1];
}

// Accepts an optional sign, digits and at most one dot: "3", "-1", "1.2"
bool BitcoinExchange::parseNumber(const std::string &text, double &number)
{
	std::size_t i = 0;
	int         digits = 0;
	int         dots = 0;

	if (!text.empty() && (text[0] == '-' || text[0] == '+'))
		++i;
	for (; i < text.size(); ++i)
	{
		if (std::isdigit(static_cast<unsigned char>(text[i])))
			++digits;
		else if (text[i] == '.')
			++dots;
		else
			return false;
	}
	if (digits == 0 || dots > 1)
		return false;
	number = std::strtod(text.c_str(), NULL);
	return true;
}

void BitcoinExchange::loadDatabase(const std::string &path)
{
	std::ifstream file(path.c_str());
	std::string   line;

	if (!file)
		throw std::runtime_error("could not open database " + path + ".");
	if (!std::getline(file, line) || line != "date,exchange_rate")
		throw std::runtime_error("invalid database header.");
	while (std::getline(file, line))
	{
		std::size_t comma = line.find(',');
		double      rate;

		if (comma == std::string::npos || !isValidDate(line.substr(0, comma))
			|| !parseNumber(line.substr(comma + 1), rate) || rate < 0)
			throw std::runtime_error("invalid database line => " + line);
		_rates[line.substr(0, comma)] = rate;
	}
	if (_rates.empty())
		throw std::runtime_error("empty database.");
}

// Exact date if it exists, otherwise the closest earlier one
double BitcoinExchange::rateAt(const std::string &date) const
{
	// upper_bound gives the first date AFTER ours, so the answer is just before it
	std::map<std::string, double>::const_iterator it = _rates.upper_bound(date);

	if (it == _rates.begin())
		throw std::runtime_error("no exchange rate available => " + date);
	--it;
	return it->second;
}

void BitcoinExchange::processLine(const std::string &line) const
{
	std::size_t separator = line.find(" | ");
	double      value;

	if (separator == std::string::npos || !isValidDate(line.substr(0, separator))
		|| !parseNumber(line.substr(separator + 3), value))
		throw std::runtime_error("bad input => " + line);
	if (line[separator + 3] == '-')
		throw std::runtime_error("not a positive number.");
	if (value > 1000)
		throw std::runtime_error("too large a number.");

	std::string date = line.substr(0, separator);
	double      result = value * rateAt(date);
	std::cout << date << " => " << value << " = " << result << std::endl;
}

void BitcoinExchange::processFile(const std::string &path) const
{
	std::ifstream file(path.c_str());
	std::string   line;
	bool          isFirstLine = true;

	if (!file)
		throw std::runtime_error("could not open file.");

	// The default of 6 digits would print big results as 4.71159e+07
	std::cout << std::setprecision(10);
	while (std::getline(file, line))
	{
		bool isHeader = isFirstLine && line == "date | value";

		isFirstLine = false;
		if (isHeader)
			continue;
		// One bad line must not stop the following ones
		try
		{
			processLine(line);
		}
		catch (const std::exception &e)
		{
			std::cerr << "Error: " << e.what() << std::endl;
		}
	}
	if (isFirstLine)
		throw std::runtime_error("empty file.");
}

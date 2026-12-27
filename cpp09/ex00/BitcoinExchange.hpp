#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange
{
private:
	// date -> exchange rate, always sorted by date
	std::map<std::string, double> _rates;

	static bool isValidDate(const std::string &date);
	static bool parseNumber(const std::string &text, double &number);

	double rateAt(const std::string &date) const;
	void   processLine(const std::string &line) const;

public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange &operator=(const BitcoinExchange &other);
	~BitcoinExchange();

	void loadDatabase(const std::string &path);
	void processFile(const std::string &path) const;
};

#endif

#include "ScalarConverter.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cerrno>
#include <cctype>
#include <cmath>
#include <limits>
#include <iomanip>

/* ************************************************************************** */
/*  Canonical form (private: the class can't be instantiated)                 */
/* ************************************************************************** */

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter&) {}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter&)
{
	return *this;
}

ScalarConverter::~ScalarConverter() {}

/* ************************************************************************** */
/*  Type detection                                                            */
/* ************************************************************************** */

enum LiteralType
{
	TYPE_CHAR,
	TYPE_INT,
	TYPE_FLOAT,
	TYPE_DOUBLE,
	TYPE_PSEUDO_FLOAT,
	TYPE_PSEUDO_DOUBLE,
	TYPE_INVALID
};

static bool isCharLiteral(const std::string& s)
{
	// 'c' form
	if (s.length() == 3 && s[0] == '\'' && s[2] == '\'')
		return true;
	// c form (a single non-digit printable character)
	if (s.length() == 1 && !std::isdigit(static_cast<unsigned char>(s[0]))
		&& std::isprint(static_cast<unsigned char>(s[0])))
		return true;
	return false;
}

static bool isIntLiteral(const std::string& s)
{
	size_t i = 0;

	if (s.empty())
		return false;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (i == s.length())
		return false;
	for (; i < s.length(); i++)
		if (!std::isdigit(static_cast<unsigned char>(s[i])))
			return false;
	return true;
}

// [+-]digits.digits  (at least one digit, exactly one dot)
static bool isDecimalBody(const std::string& s)
{
	size_t	i = 0;
	bool	hasDigit = false;
	bool	hasDot = false;

	if (s.empty())
		return false;
	if (s[i] == '+' || s[i] == '-')
		i++;
	for (; i < s.length(); i++)
	{
		if (std::isdigit(static_cast<unsigned char>(s[i])))
			hasDigit = true;
		else if (s[i] == '.' && !hasDot)
			hasDot = true;
		else
			return false;
	}
	return hasDigit && hasDot;
}

static bool isFloatLiteral(const std::string& s)
{
	if (s.length() < 2 || s[s.length() - 1] != 'f')
		return false;
	return isDecimalBody(s.substr(0, s.length() - 1));
}

static bool isDoubleLiteral(const std::string& s)
{
	return isDecimalBody(s);
}

static LiteralType detectType(const std::string& s)
{
	if (s == "nanf" || s == "+inff" || s == "-inff" || s == "inff")
		return TYPE_PSEUDO_FLOAT;
	if (s == "nan" || s == "+inf" || s == "-inf" || s == "inf")
		return TYPE_PSEUDO_DOUBLE;
	if (isCharLiteral(s))
		return TYPE_CHAR;
	if (isIntLiteral(s))
		return TYPE_INT;
	if (isFloatLiteral(s))
		return TYPE_FLOAT;
	if (isDoubleLiteral(s))
		return TYPE_DOUBLE;
	return TYPE_INVALID;
}

/* ************************************************************************** */
/*  Printing helpers                                                          */
/* ************************************************************************** */

static bool isNan(double v)
{
	return v != v;
}

static bool isInf(double v)
{
	return v == std::numeric_limits<double>::infinity()
		|| v == -std::numeric_limits<double>::infinity();
}

static void printChar(double v)
{
	std::cout << "char: ";
	if (isNan(v) || isInf(v)
		|| v < static_cast<double>(std::numeric_limits<char>::min())
		|| v > static_cast<double>(std::numeric_limits<char>::max()))
	{
		std::cout << "impossible" << std::endl;
		return;
	}
	char c = static_cast<char>(v);
	if (!std::isprint(static_cast<unsigned char>(c)))
		std::cout << "Non displayable" << std::endl;
	else
		std::cout << "'" << c << "'" << std::endl;
}

static void printInt(double v)
{
	std::cout << "int: ";
	if (isNan(v) || isInf(v)
		|| v < static_cast<double>(std::numeric_limits<int>::min())
		|| v > static_cast<double>(std::numeric_limits<int>::max()))
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(v) << std::endl;
}

// Whole numbers print in full with one decimal (42 -> 42.0,
// 2147483647 -> 2147483647.0). Others use the default formatting.
static std::string formatNumber(double v)
{
	std::ostringstream oss;

	if (v == std::floor(v) && std::fabs(v) < 1e15)
		oss << std::fixed << std::setprecision(1) << v;
	else
		oss << v;
	return oss.str();
}

static void printFloat(float f)
{
	std::cout << "float: ";
	if (f != f)
		std::cout << "nanf" << std::endl;
	else if (f == std::numeric_limits<float>::infinity())
		std::cout << "+inff" << std::endl;
	else if (f == -std::numeric_limits<float>::infinity())
		std::cout << "-inff" << std::endl;
	else
	{
		std::cout << formatNumber(static_cast<double>(f)) << "f" << std::endl;
	}
}

static void printDouble(double d)
{
	std::cout << "double: ";
	if (isNan(d))
		std::cout << "nan" << std::endl;
	else if (d == std::numeric_limits<double>::infinity())
		std::cout << "+inf" << std::endl;
	else if (d == -std::numeric_limits<double>::infinity())
		std::cout << "-inf" << std::endl;
	else
	{
		std::cout << formatNumber(d) << std::endl;
	}
}

static void printImpossible()
{
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
}

/* ************************************************************************** */
/*  From each detected type, cast explicitly to the three others              */
/* ************************************************************************** */

static void fromChar(char c)
{
	printChar(static_cast<double>(c));
	printInt(static_cast<double>(c));
	printFloat(static_cast<float>(c));
	printDouble(static_cast<double>(c));
}

static void fromInt(int i)
{
	printChar(static_cast<double>(i));
	printInt(static_cast<double>(i));
	printFloat(static_cast<float>(i));
	printDouble(static_cast<double>(i));
}

static void fromFloat(float f)
{
	printChar(static_cast<double>(f));
	printInt(static_cast<double>(f));
	printFloat(f);
	printDouble(static_cast<double>(f));
}

static void fromDouble(double d)
{
	printChar(d);
	printInt(d);
	// A finite double bigger than FLT_MAX would overflow a float.
	if (!isNan(d) && !isInf(d)
		&& std::fabs(d) > static_cast<double>(std::numeric_limits<float>::max()))
		std::cout << "float: impossible" << std::endl;
	else
		printFloat(static_cast<float>(d));
	printDouble(d);
}

/* ************************************************************************** */
/*  Entry point                                                               */
/* ************************************************************************** */

void ScalarConverter::convert(const std::string& literal)
{
	LiteralType	type = detectType(literal);
	double		d;

	switch (type)
	{
	case TYPE_CHAR:
		fromChar(literal.length() == 3 ? literal[1] : literal[0]);
		break;

	case TYPE_INT:
	{
		errno = 0;
		long l = std::strtol(literal.c_str(), NULL, 10);
		if (errno != ERANGE
			&& l >= static_cast<long>(std::numeric_limits<int>::min())
			&& l <= static_cast<long>(std::numeric_limits<int>::max()))
		{
			fromInt(static_cast<int>(l));
			break;
		}
		// Too big for an int: keep the value as a double instead.
		errno = 0;
		d = std::strtod(literal.c_str(), NULL);
		if (errno == ERANGE && isInf(d))
			printImpossible();
		else
			fromDouble(d);
		break;
	}

	case TYPE_FLOAT:
		errno = 0;
		d = std::strtod(literal.c_str(), NULL); // stops at the trailing 'f'
		if ((errno == ERANGE && isInf(d))
			|| std::fabs(d) > static_cast<double>(std::numeric_limits<float>::max()))
			printImpossible();
		else
			fromFloat(static_cast<float>(d));
		break;

	case TYPE_DOUBLE:
		errno = 0;
		d = std::strtod(literal.c_str(), NULL);
		if (errno == ERANGE && isInf(d))
			printImpossible();
		else
			fromDouble(d);
		break;

	case TYPE_PSEUDO_FLOAT:
		if (literal == "nanf")
			fromFloat(std::numeric_limits<float>::quiet_NaN());
		else if (literal[0] == '-')
			fromFloat(-std::numeric_limits<float>::infinity());
		else
			fromFloat(std::numeric_limits<float>::infinity());
		break;

	case TYPE_PSEUDO_DOUBLE:
		if (literal == "nan")
			fromDouble(std::numeric_limits<double>::quiet_NaN());
		else if (literal[0] == '-')
			fromDouble(-std::numeric_limits<double>::infinity());
		else
			fromDouble(std::numeric_limits<double>::infinity());
		break;

	default:
		printImpossible();
	}
}

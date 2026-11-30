#include "ScalarConverter.hpp"

#include <cctype>
#include <cfloat>
#include <climits>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter &) {}
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &) { return *this; }
ScalarConverter::~ScalarConverter() {}

namespace
{
	enum Type { CHAR, INT, FLOAT, DOUBLE, PSEUDO, INVALID };

	bool isPseudo(const std::string &s)
	{
		return s == "nan" || s == "+inf" || s == "-inf"
			|| s == "nanf" || s == "+inff" || s == "-inff";
	}

	bool isIntLiteral(const std::string &s)
	{
		size_t i = 0;
		if (s[i] == '+' || s[i] == '-')
			i++;
		if (i == s.size())
			return false;
		for (; i < s.size(); i++)
			if (!std::isdigit(static_cast<unsigned char>(s[i])))
				return false;
		return true;
	}

	bool isDecimal(const std::string &s, size_t end)
	{
		size_t i = 0;
		int digits = 0;
		int dots = 0;
		if (end > 0 && (s[0] == '+' || s[0] == '-'))
			i++;
		for (; i < end; i++)
		{
			if (std::isdigit(static_cast<unsigned char>(s[i])))
				digits++;
			else if (s[i] == '.')
				dots++;
			else
				return false;
		}
		return digits > 0 && dots == 1;
	}

	Type detect(const std::string &s)
	{
		if (s.empty())
			return INVALID;
		if (isPseudo(s))
			return PSEUDO;
		if (s.size() == 3 && s[0] == '\'' && s[2] == '\'')
			return CHAR;
		if (s.size() == 1 && !std::isdigit(static_cast<unsigned char>(s[0])))
			return CHAR;
		if (isIntLiteral(s))
			return INT;
		if (s.size() > 1 && s[s.size() - 1] == 'f' && isDecimal(s, s.size() - 1))
			return FLOAT;
		if (isDecimal(s, s.size()))
			return DOUBLE;
		return INVALID;
	}

	bool isNan(double d) { return d != d; }
	bool isInf(double d) { return d > DBL_MAX || d < -DBL_MAX; }

	std::string format(double d, bool isFloat)
	{
		std::string r;
		for (int p = 1; p <= 20; p++)
		{
			std::ostringstream oss;
			oss << std::fixed << std::setprecision(p) << d;
			r = oss.str();
			double back = std::strtod(r.c_str(), NULL);
			if (isFloat ? static_cast<float>(back) == static_cast<float>(d) : back == d)
				break;
		}
		return r;
	}

	void printChar(double d)
	{
		std::cout << "char: ";
		if (isNan(d) || isInf(d) || d < 0 || d > 127)
			std::cout << "impossible" << std::endl;
		else
		{
			char c = static_cast<char>(d);
			if (!std::isprint(static_cast<unsigned char>(c)))
				std::cout << "Non displayable" << std::endl;
			else
				std::cout << "'" << c << "'" << std::endl;
		}
	}

	void printInt(double d)
	{
		std::cout << "int: ";
		if (isNan(d) || d < -2147483648.0 || d > 2147483647.0)
			std::cout << "impossible" << std::endl;
		else
			std::cout << static_cast<int>(d) << std::endl;
	}

	void printFloat(double d)
	{
		std::cout << "float: ";
		if (isNan(d))
			std::cout << "nanf" << std::endl;
		else if (isInf(d))
			std::cout << (d > 0 ? "+inff" : "-inff") << std::endl;
		else if (d > FLT_MAX || d < -FLT_MAX)
			std::cout << "impossible" << std::endl;
		else
		{
			std::cout << format(static_cast<float>(d), true) << "f" << std::endl;
		}
	}

	void printDouble(double d)
	{
		std::cout << "double: ";
		if (isNan(d))
			std::cout << "nan" << std::endl;
		else if (isInf(d))
			std::cout << (d > 0 ? "+inf" : "-inf") << std::endl;
		else
		{
			std::cout << format(d, false) << std::endl;
		}
	}

	void printAll(double d)
	{
		printChar(d);
		printInt(d);
		printFloat(d);
		printDouble(d);
	}
}

void ScalarConverter::convert(const std::string &literal)
{
	switch (detect(literal))
	{
	case CHAR:
	{
		char c = (literal.size() == 3) ? literal[1] : literal[0];
		printAll(static_cast<double>(c));
		break;
	}
	case INT:
		printAll(std::strtod(literal.c_str(), NULL));
		break;
	case FLOAT:
		printAll(static_cast<double>(std::strtod(literal.c_str(), NULL)));
		break;
	case DOUBLE:
		printAll(std::strtod(literal.c_str(), NULL));
		break;
	case PSEUDO:
	{
		std::string s = literal;
		if (s == "nanf" || s == "+inff" || s == "-inff")
			s.erase(s.size() - 1);
		printAll(std::strtod(s.c_str(), NULL));
		break;
	}
	default:
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
	}
}
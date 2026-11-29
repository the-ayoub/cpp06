#include "ScalarConverter.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <cctype>
#include <cmath>
#include <limits>

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter &other) {
	(void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other) {
	(void)other;
	return *this;
}

ScalarConverter::~ScalarConverter() {}

bool ScalarConverter::isPseudoFloat(const std::string &literal) {
	return (literal == "nanf" || literal == "+inff"
		|| literal == "-inff" || literal == "inff");
}

bool ScalarConverter::isPseudoDouble(const std::string &literal) {
	return (literal == "nan" || literal == "+inf"
		|| literal == "-inf" || literal == "inf");
}

bool ScalarConverter::isCharLiteral(const std::string &literal) {
	if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'')
		return true;
	if (literal.length() == 1
		&& !std::isdigit(static_cast<unsigned char>(literal[0])))
		return true;
	return false;
}

bool ScalarConverter::isIntLiteral(const std::string &literal) {
	size_t i = 0;

	if (literal.empty())
		return false;
	if (literal[i] == '+' || literal[i] == '-')
		++i;
	if (i == literal.length())
		return false;
	for (; i < literal.length(); ++i) {
		if (!std::isdigit(static_cast<unsigned char>(literal[i])))
			return false;
	}

	errno = 0;
	char *endPtr = NULL;
	long value = std::strtol(literal.c_str(), &endPtr, 10);
	if (errno == ERANGE || *endPtr != '\0'
		|| value < static_cast<long>(INT_MIN)
		|| value > static_cast<long>(INT_MAX))
		return false;
	return true;
}

static bool hasValidDecimalFormat(const std::string &numStr) {
	size_t i = 0;
	bool hasDot = false;
	bool hasDigitBeforeDot = false;
	bool hasDigitAfterDot = false;

	if (numStr.empty())
		return false;
	if (numStr[i] == '+' || numStr[i] == '-')
		++i;
	for (; i < numStr.length(); ++i) {
		unsigned char c = static_cast<unsigned char>(numStr[i]);
		if (std::isdigit(c)) {
			if (!hasDot)
				hasDigitBeforeDot = true;
			else
				hasDigitAfterDot = true;
		} else if (c == '.' && !hasDot) {
			hasDot = true;
		} else {
			return false;
		}
	}
	return (hasDot && hasDigitBeforeDot && hasDigitAfterDot);
}

bool ScalarConverter::isFloatLiteral(const std::string &literal) {
	if (literal.length() < 2 || literal[literal.length() - 1] != 'f')
		return false;
	std::string core = literal.substr(0, literal.length() - 1);
	if (!hasValidDecimalFormat(core))
		return false;

	errno = 0;
	char *endPtr = NULL;
	std::strtof(core.c_str(), &endPtr);
	return (errno != ERANGE && *endPtr == '\0');
}

bool ScalarConverter::isDoubleLiteral(const std::string &literal) {
	if (!hasValidDecimalFormat(literal))
		return false;

	errno = 0;
	char *endPtr = NULL;
	std::strtod(literal.c_str(), &endPtr);
	return (errno != ERANGE && *endPtr == '\0');
}

ScalarConverter::LiteralType ScalarConverter::detectType(const std::string &literal) {
	if (isPseudoFloat(literal))
		return TYPE_PSEUDO_FLOAT;
	if (isPseudoDouble(literal))
		return TYPE_PSEUDO_DOUBLE;
	if (isCharLiteral(literal))
		return TYPE_CHAR;
	if (isIntLiteral(literal))
		return TYPE_INT;
	if (isFloatLiteral(literal))
		return TYPE_FLOAT;
	if (isDoubleLiteral(literal))
		return TYPE_DOUBLE;
	return TYPE_INVALID;
}

static void printCharFromDouble(double val) {
	if (std::isnan(val) || std::isinf(val)
		|| val < static_cast<double>(CHAR_MIN)
		|| val > static_cast<double>(CHAR_MAX)) {
		std::cout << "char: impossible" << std::endl;
		return;
	}
	char c = static_cast<char>(val);
	if (!std::isprint(static_cast<unsigned char>(c)))
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << c << "'" << std::endl;
}

static void printIntFromDouble(double val) {
	if (std::isnan(val) || std::isinf(val)
		|| val < static_cast<double>(INT_MIN)
		|| val > static_cast<double>(INT_MAX)) {
		std::cout << "int: impossible" << std::endl;
		return;
	}
	std::cout << "int: " << static_cast<int>(val) << std::endl;
}

static void printFloatFromDouble(double val) {
	float f = static_cast<float>(val);
	if (std::isnan(f)) {
		std::cout << "float: nanf" << std::endl;
		return;
	}
	if (std::isinf(f)) {
		if (f < 0.0f)
			std::cout << "float: -inff" << std::endl;
		else
			std::cout << "float: +inff" << std::endl;
		return;
	}
	double intPart;
	if (std::modf(static_cast<double>(f), &intPart) == 0.0)
		std::cout << "float: " << std::fixed << std::setprecision(1) << f << "f" << std::endl;
	else
		std::cout << "float: " << f << "f" << std::endl;
}

static void printDoubleValue(double val) {
	if (std::isnan(val)) {
		std::cout << "double: nan" << std::endl;
		return;
	}
	if (std::isinf(val)) {
		if (val < 0.0)
			std::cout << "double: -inf" << std::endl;
		else
			std::cout << "double: +inf" << std::endl;
		return;
	}
	double intPart;
	if (std::modf(val, &intPart) == 0.0)
		std::cout << "double: " << std::fixed << std::setprecision(1) << val << std::endl;
	else
		std::cout << "double: " << val << std::endl;
}

void ScalarConverter::convert(const std::string &literal) {
	LiteralType type = detectType(literal);
	double val = 0.0;

	if (type == TYPE_INVALID) {
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
		return;
	}

	if (type == TYPE_CHAR) {
		char c = (literal.length() == 3) ? literal[1] : literal[0];
		val = static_cast<double>(c);
	} else if (type == TYPE_INT) {
		int i = static_cast<int>(std::strtol(literal.c_str(), NULL, 10));
		val = static_cast<double>(i);
	} else if (type == TYPE_FLOAT) {
		std::string core = literal.substr(0, literal.length() - 1);
		float f = std::strtof(core.c_str(), NULL);
		val = static_cast<double>(f);
	} else if (type == TYPE_DOUBLE) {
		val = std::strtod(literal.c_str(), NULL);
	} else if (type == TYPE_PSEUDO_FLOAT) {
		float f;
		if (literal == "nanf")
			f = std::numeric_limits<float>::quiet_NaN();
		else if (literal == "-inff")
			f = -std::numeric_limits<float>::infinity();
		else
			f = std::numeric_limits<float>::infinity();
		val = static_cast<double>(f);
	} else if (type == TYPE_PSEUDO_DOUBLE) {
		if (literal == "nan")
			val = std::numeric_limits<double>::quiet_NaN();
		else if (literal == "-inf")
			val = -std::numeric_limits<double>::infinity();
		else
			val = std::numeric_limits<double>::infinity();
	}

	printCharFromDouble(val);
	printIntFromDouble(val);
	printFloatFromDouble(val);
	printDoubleValue(val);
}
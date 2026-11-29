#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP

# include <string>

class ScalarConverter {
private:
	enum LiteralType {
		TYPE_CHAR,
		TYPE_INT,
		TYPE_FLOAT,
		TYPE_DOUBLE,
		TYPE_PSEUDO_FLOAT,
		TYPE_PSEUDO_DOUBLE,
		TYPE_INVALID
	};

	ScalarConverter();
	ScalarConverter(const ScalarConverter &other);
	ScalarConverter &operator=(const ScalarConverter &other);
	~ScalarConverter();

	static LiteralType	detectType(const std::string &literal);
	static bool			isPseudoFloat(const std::string &literal);
	static bool			isPseudoDouble(const std::string &literal);
	static bool			isCharLiteral(const std::string &literal);
	static bool			isIntLiteral(const std::string &literal);
	static bool			isFloatLiteral(const std::string &literal);
	static bool			isDoubleLiteral(const std::string &literal);

public:
	static void			convert(const std::string &literal);
};

#endif
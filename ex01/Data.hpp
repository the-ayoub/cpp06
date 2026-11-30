#ifndef DATA_HPP
#define DATA_HPP

#include <string>

struct Data
{
	std::string	name;
	int			value;

	Data();
	Data(const std::string &name, int value);
	Data(const Data &other);
	Data &operator=(const Data &other);
	~Data();
};

#endif
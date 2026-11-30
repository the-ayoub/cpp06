#include "Data.hpp"

Data::Data() : name("default"), value(0) {}

Data::Data(const std::string &name, int value) : name(name), value(value) {}

Data::Data(const Data &other) : name(other.name), value(other.value) {}

Data &Data::operator=(const Data &other)
{
	if (this != &other)
	{
		name = other.name;
		value = other.value;
	}
	return *this;
}

Data::~Data() {}
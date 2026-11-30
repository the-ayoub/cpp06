#include <iostream>
#include "Serializer.hpp"
#include "Data.hpp"

int main()
{
	Data data("42 Madrid", 42);

	uintptr_t raw = Serializer::serialize(&data);
	Data *ptr = Serializer::deserialize(raw);

	std::cout << "Original pointer:     " << &data << std::endl;
	std::cout << "Serialized (uintptr): " << raw << std::endl;
	std::cout << "Deserialized pointer: " << ptr << std::endl;

	if (ptr == &data)
		std::cout << "OK: the pointers are equal" << std::endl;
	else
		std::cout << "KO: the pointers differ" << std::endl;

	std::cout << "name:  " << ptr->name << std::endl;
	std::cout << "value: " << ptr->value << std::endl;
	return 0;
}
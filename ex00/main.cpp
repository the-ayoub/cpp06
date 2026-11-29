#include "ScalarConverter.hpp"
#include <iostream>

int main(int argc, char **argv) {
	if (argc == 2) {
		ScalarConverter::convert(argv[1]);
		return 0;
	}

	const std::string samples[] = {
		"0",
		"nan",
		"42.0f",
		"-4.2f",
		"-4.2",
		"'a'",
		"127",
		"2147483647",
		"2147483648",
		"+inf",
		"-inff",
		"nanf",
		"invalid"
	};
	const size_t count = sizeof(samples) / sizeof(samples[0]);

	for (size_t i = 0; i < count; ++i) {
		std::cout << "=== Input: [" << samples[i] << "] ===" << std::endl;
		ScalarConverter::convert(samples[i]);
		std::cout << std::endl;
	}

	return 0;
}
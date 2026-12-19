#include "Serializer.hpp"
#include <iostream>

int main()
{
	Data data;
	data.id = 42;
	data.name = "Marvin";
	data.value = 4.2;

	uintptr_t	raw = Serializer::serialize(&data);
	Data*		back = Serializer::deserialize(raw);

	std::cout << "Original address:      " << &data << std::endl;
	std::cout << "Serialized (uintptr_t): " << raw << std::endl;
	std::cout << "Deserialized address:  " << back << std::endl;

	if (back == &data)
		std::cout << "OK: pointers compare equal" << std::endl;
	else
		std::cout << "KO: pointers differ" << std::endl;

	std::cout << "Data through deserialized pointer: id=" << back->id
			  << ", name=" << back->name
			  << ", value=" << back->value << std::endl;
	return 0;
}

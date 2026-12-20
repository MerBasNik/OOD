//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_COMMANDINPUT_H
#define OOD_COMMANDINPUT_H

#include <istream>
#include <stdexcept>

template <typename T>
T ReadArgument(std::istream& args)
{
	T value;
	if (!(args >> value))
	{
		throw std::invalid_argument("Проверьте аргументы команды");
	}
	return value;
}

#endif // OOD_COMMANDINPUT_H

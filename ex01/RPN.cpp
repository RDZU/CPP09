/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razamora <razamora@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 18:26:47 by razamora          #+#    #+#             */
/*   Updated: 2026/06/17 18:26:47 by razamora         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"


RPN::RPN()
{
	signs[0] = '+';
	signs[1] = '-';
	signs[2] = '*';
	signs[3] = '/';

	std::cout << "RPN default constructor called." << std::endl;

}

RPN::~RPN()
{
	std::cout << "RPN destructor called." << std::endl;
}

RPN::RPN(const RPN& other)
{
	*this = other;
}

RPN& RPN::operator=(const RPN& other)
{
	if (this != &other)
	{
		this->stack = other.stack;
	}
	return *this;
}

void RPN::checkInput(const std::string& arguments)
{
	for (size_t i = 0; i < arguments.size(); ++i)
	{
		if (!std::isdigit(arguments[i]) && !std::isspace(arguments[i]) &&
			arguments[i] != '+' && arguments[i] != '-' &&
			arguments[i] != '*' && arguments[i] != '/')
		{
			throw std::invalid_argument("Invalid character in input");
		}
	//	std::cout << "Checking: " << arguments[i] << std::endl;
		if (std::isdigit(arguments[i]) &&  std::isdigit(arguments[i + 1]))
		{
			throw std::invalid_argument("Invalid number should be single digit");
		}
	}
}

long long RPN::processOperation(char op, long long a, long long b)
{
	switch (op)
	{
		case '+':
			return a + b;
		case '-':
			return a - b;
		case '*':
			return a * b;
		case '/':
			if (b == 0)
				throw std::runtime_error("Division by zero");
			return a / b;
		default:
			throw std::invalid_argument("Invalid operator");
	}
}

int RPN::execute(const std::string& input)
{
	checkInput(input);

	for (size_t i = 0; i < input.size(); ++i)
	{
		if (std::isspace(input[i]))
			continue;

		if (std::isdigit(input[i]))
		{
			stack.push(input[i] - '0');
		}
		else if (input[i] == '+' || input[i] == '-' ||
				 input[i] == '*' || input[i] == '/')
		{
			if (stack.size() < 2 )
				throw std::runtime_error("Not enough operands for operation");

			long long b = stack.top();
			stack.pop();

			long long a = stack.top();
			stack.pop();

			long long result = processOperation(input[i], a, b);
			if (result > std::numeric_limits<int>::max() || result < std::numeric_limits<int>::min())
				throw std::overflow_error("Result exceeds integer limits");
			//std ::cout << "Processing: " << a << " " << input[i] << " " << b << " = " << result << std::endl;
			stack.push(result);
		}
	}
		if (stack.size() != 1)
			throw std::runtime_error("Not enough operands for operation");


	return getResult();
}

int RPN::getResult() const
{
	return stack.top();
}


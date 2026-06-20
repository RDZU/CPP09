/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razamora <razamora@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 23:20:19 by razamora          #+#    #+#             */
/*   Updated: 2026/05/14 23:55:16 by razamora         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

int main (int argc, char **argv)
{
	RPN *rpn = new RPN();
	int result = 0;
	try
	{
		if (argc != 2)
			throw std::invalid_argument("Usage: ./RPN");

		//rpn->checkInput(argv[1]);
		 result = rpn->execute(argv[1]);
		std::cout << "Result: " << result << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << std::endl;
		delete rpn;
		return (1);
	}
	delete rpn;

	return (0);
}
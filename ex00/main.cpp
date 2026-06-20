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


#include <iostream>
#include "BitcoinExchange.hpp"


int main(int argc, char **argv)
{
	if (argc == 2)
	{
		//std::cout << "Usage: " << argv[0] << " <string>" << std::endl;
		if (std::string(argv[1]) == "data.csv")
		{
			std::cout << "Error: input file cannot be the database file" << std::endl;
			return 1;
		}
		std::string fileInput = argv[1];
		BitcoinExchange *btc = new BitcoinExchange();
		try
		{
			{
				btc->loadData("data.csv");
				btc->processInput(fileInput);
			}
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
		delete btc;
	}
	else
	{
		std::cout << "Error: A file is required " << "argc: " << argc << std::endl;
	}
	return 0;
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razamora <razamora@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 18:26:05 by razamora          #+#    #+#             */
/*   Updated: 2026/06/17 18:26:05 by razamora         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP
#include <iostream>
#include <algorithm>
#include <map>
#include <ostream>
#include <sstream>
#include <fstream>
#include <exception>
#include <climits>
#include <cstdlib>




class BitcoinExchange
{
	private:
		std::map<std::string, double> _dataBase;
		std::string shortDate(const std::string& date);
		bool isValidDate(const std::string& date);

	public:
		BitcoinExchange();
		~BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& other);
		BitcoinExchange& operator=(const BitcoinExchange& other);
		void loadData(const std::string& filename);
		void processInput(const std::string& filename);
		void printresult(const std::string& filename);
};

#endif
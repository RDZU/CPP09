/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razamora <razamora@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 18:26:02 by razamora          #+#    #+#             */
/*   Updated: 2026/06/17 18:26:02 by razamora         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

// but you must answer one question
BitcoinExchange::BitcoinExchange()
{
	std::cout<< "BitcoinExchange default Constructor called"<<std::endl;
}

BitcoinExchange::~BitcoinExchange()
{
	std::cout<< "BitcoinExchange destructor called"<<std::endl;
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other)
{
	*this = other;
}

BitcoinExchange&	BitcoinExchange::operator=(const BitcoinExchange& other)
{
	if (this != &other)
	{
		this->_dataBase = other._dataBase;
	}
	return (*this);
}

bool BitcoinExchange::isValidDate(const std::string& date)
{
	if (date.length() != 11 || date[4] != '-' || date[7] != '-')
	{
		std::cout << "here: " << date.length() << date[0] << date[7] << std::endl;
		return false;
	}
	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());
	// std::cout << "Parsed date: " << year << "-" << month << "-" << day << std::endl;
	if (year < 2009 || month < 1 || month > 12 || day < 1 || day > 31)
		return false;
	if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
		return false;
	if (month == 2 && day > 28)
		return false;
	return true;
}


void BitcoinExchange::loadData(const std::string& filename)
{
	std::ifstream database(filename.c_str());
	if (!database.is_open())
	{
		throw std::runtime_error("Error: could not open file " + filename);
	}
	std::string line;
	while (std::getline(database, line))
	{
		std::istringstream ss(line);
		std::string date;
		double value;
		if (std::getline(ss, date, ',') && ss >> value)
		{
			_dataBase[date] = value;
		}
	}

}

void BitcoinExchange::processInput(const std::string& filename)
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
	{
		throw std::runtime_error("Error: could not open file " + filename);
	}
	std::string line;
	while (std::getline(file, line))
	{
		std::istringstream ss(line);
		std::string date;
		double value;
		if (std::getline(ss, date, '|') && ss >> value)
		{
			std::stringstream valueStream;
			valueStream << value;
			double ld;
			valueStream >> ld;
			if (!isValidDate(date) )
			{
				// std::cout << date << std::endl;
				std::cout << "Error: bad date => " << line << std::endl;
				continue;
			}
			else if (ld > 1000)
			{
				std::cout << "Error: too large a number." << std::endl;
				continue;
			}
			else if (ld < 0)
			{
				std::cout << "Error: not a positive number." << std::endl;
				continue;
			}
			
			// Find the closest date in the database
			std::string closest = shortDate(date);
			if (!closest.empty())
			{
				double rate = _dataBase[closest];
				std::cout << date << " => " << value << " = " << value * rate << std::endl;
			}
			else
			{
				std::cout << "Error: no data available for date " << date << std::endl;
			}
		}
		else
		{
			std::cout << "Error: bad input => " << date <<" "<< std::endl;
		}
	}
	file.close();
}

std::string BitcoinExchange::shortDate(const std::string& date)
{
	std::map<std::string, double>::iterator it = _dataBase.lower_bound(date);
	if (it == _dataBase.end())
	{
		return _dataBase.rbegin()->first; // Return the last date if no match
	}
	if (it->first == date)
	{
		return it->first; // Exact match
	}
	if (it == _dataBase.begin())
	{
		return ""; 
	}
	return (--it)->first; // Return the closest earlier date
}

void BitcoinExchange::printresult(const std::string& filename)
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
	{
		throw std::runtime_error("Error: could not open file " + filename);
	}
	std::string line;
	while (std::getline(file, line))
	{
		std::istringstream ss(line);
		std::string date;
		double value;
		if (std::getline(ss, date, '|') && ss >> value)
		{
			// Find the closest date in the database
			std::string closest = shortDate(date);
			if (!closest.empty())
			{
				_dataBase[closest];
			//	std::cout << date << " => " << value << " = " << value * rate << std::endl;
			}
			else
			{
				std::cout << "Error: no data available for date " << date << std::endl;
			}
		}
	}
	file.close();
}

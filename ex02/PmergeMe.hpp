/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razamora <razamora@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 18:27:02 by razamora          #+#    #+#             */
/*   Updated: 2026/06/17 18:27:02 by razamora         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef PmergeMe_HPP
#define PmergeMe_HPP
#include <iostream>
#include <stdexcept>
#include <vector>
#include <deque>
#include <ctime>
#include <cstdlib>
#include <string>
#include <sstream>
#include <cstdio>

class PmergeMe
{
	private:
		std::vector<int> _vector;
		std::deque<int> _deque;

		std::vector<int> buildJacobsthalOrder(int size);
		void fordJohnsonSortVector(std::vector<int>& vec);
		void fordJohnsonSortDeque(std::deque<int>& deq);

		void printContainer(const std::vector<int>& vec, const std::string& message);
		void printContainer(const std::deque<int>& deq, const std::string& message);

	public:
		PmergeMe();
		~PmergeMe();
		PmergeMe(const PmergeMe& other);
		PmergeMe& operator=(const PmergeMe& other);

		void parse(int argc, char** argv);
		void runVector();
		void runDeque();
		void run(int argc, char** argv);
};

#endif
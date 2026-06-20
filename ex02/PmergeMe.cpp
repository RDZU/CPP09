/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razamora <razamora@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 18:26:58 by razamora          #+#    #+#             */
/*   Updated: 2026/06/17 18:26:58 by razamora         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
{
	std::cout << "PmergeMe default constructor called." << std::endl;
}

PmergeMe::~PmergeMe()
{
	std::cout << "PmergeMe destructor called." << std::endl;
}

PmergeMe::PmergeMe(const PmergeMe& other)
{
	_vector = other._vector;
	_deque = other._deque;
}


PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
	if (this != &other)
	{
		_vector = other._vector;
		_deque = other._deque;
	}
	return *this;
}
void PmergeMe::parse(int argc, char** argv)
{
	for (int i = 1; i < argc; ++i)
	{
		std::string arg(argv[i]);
		for (size_t j = 0; j < arg.size(); ++j)
		{
			if (!std::isdigit(arg[j]))
			{
				throw std::invalid_argument("Error: Invalid input. Only positive integers are allowed.");
			}
		}
		int value = std::atoi(arg.c_str());
		_vector.push_back(value);
		_deque.push_back(value);
	}
}


void PmergeMe::run(int argc, char** argv)
{
	parse(argc, argv);
	runVector();
	runDeque();
}


void PmergeMe::runVector()
{
	//std::cout << "--- VECTOR ---" << std::endl;
	printContainer(_vector, "Before: ");
	clock_t start = clock();
	fordJohnsonSortVector(_vector);
	clock_t end = clock();
	double duration = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000; // Convert to milliseconds
	printContainer(_vector, "After: ");
	std::cout << "Time to process a range of " << _vector.size() << " elements with std::vector : " << duration << " ms" << std::endl;
}

void PmergeMe::runDeque()
{
//	std::cout << "--- DEQUE ---" << std::endl;
	//printContainer(_deque, "Before: ");
	clock_t start = clock();
	fordJohnsonSortDeque(_deque);
	clock_t end = clock();
	double duration = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000; // Convert to milliseconds
	//printContainer(_deque, "After: ");
	std::cout << "Time to process a range of " << _deque.size() << " elements with std::deque : " << duration << " ms" << std::endl;
}

void PmergeMe::printContainer(const std::vector<int>& vec, const std::string& message)
{
	std::cout << message;
	for (size_t i = 0; i < vec.size(); ++i)
	{
		std::cout << vec[i];
		if (i != vec.size() - 1)
			std::cout << " ";
	}
	std::cout << std::endl;
}

void PmergeMe::printContainer(const std::deque<int>& deq, const std::string& message)
{
	std::cout << message;
	for (size_t i = 0; i < deq.size(); ++i)
	{
		std::cout << deq[i];
		if (i != deq.size() - 1)
			std::cout << " ";
	}
	std::cout << std::endl;
}

void PmergeMe::fordJohnsonSortVector(std::vector<int>& vec)
{
	int n = static_cast<int>(vec.size());
	if (n <= 1)
		return;
	std::vector<int> larger;
	std::vector<int> smaller;

	bool hasStraggler = false;
	int straggler = 0;

	for (int i = 0; i + 1 < n; i += 2)
	{
		if (i + 1 < n)
		{
			if (vec[i] < vec[i + 1])
			{
				smaller.push_back(vec[i]);
				larger.push_back(vec[i + 1]);
			}
			else
			{
				smaller.push_back(vec[i + 1]);
				larger.push_back(vec[i]);
			}
		}
	}
	if (n % 2 != 0)
	{
		hasStraggler = true;
		straggler = vec[n - 1];
	}
	fordJohnsonSortVector(larger);

	std::vector<int> mainChain = larger;

	std::vector<int> order = buildJacobsthalOrder(static_cast<int>(smaller.size()));

	for (size_t i = 0; i < order.size(); ++i)
	{
		int index = order[i];
		if (index >= 0 && index < static_cast<int>(smaller.size()))
		{
			int value = smaller[index];
			std::vector<int>::iterator pos =
				std::lower_bound(mainChain.begin(), mainChain.end(), value);
			mainChain.insert(pos, value);
		}
	}
	if (hasStraggler)
	{
		std::vector<int>::iterator pos =
			std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
		mainChain.insert(pos, straggler);
	}

	vec = mainChain;
}

void PmergeMe::fordJohnsonSortDeque(std::deque<int>& deq)
{
	int n = static_cast<int>(deq.size());
	if (n <= 1)
		return;
	std::deque<int> larger;
	std::deque<int> smaller;

	bool hasStraggler = false;
	int straggler = 0;

	for (int i = 0; i + 1 < n; i += 2)
	{
		if (i + 1 < n)
		{
			if (deq[i] < deq[i + 1])
			{
				smaller.push_back(deq[i]);
				larger.push_back(deq[i + 1]);
			}
			else
			{
				smaller.push_back(deq[i + 1]);
				larger.push_back(deq[i]);
			}
		}
	}
	if (n % 2 != 0)
	{
		hasStraggler = true;
		straggler = deq[n - 1];
	}
	fordJohnsonSortDeque(larger);

	std::deque<int> mainChain = larger;

	std::vector<int> order = buildJacobsthalOrder(static_cast<int>(smaller.size()));

	for (size_t i = 0; i < order.size(); ++i)
	{
		int index = order[i];
		if (index >= 0 && index < static_cast<int>(smaller.size()))
		{
			int value = smaller[index];
			std::deque<int>::iterator pos =
				std::lower_bound(mainChain.begin(), mainChain.end(), value);
			mainChain.insert(pos, value);
		}
	}
	if (hasStraggler)
	{
		std::deque<int>::iterator pos =
			std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
		mainChain.insert(pos, straggler);
	}
	deq = mainChain;
}

std::vector<int> PmergeMe::buildJacobsthalOrder(int size)
{
	std::vector<int> order;
	std::vector<int> used(size, false);

	if (size <= 0)
		return order;
	
	std::vector<int> jacobsthal;
	jacobsthal.push_back(0);
	jacobsthal.push_back(1);

	while (jacobsthal.back() < size)
	{
		int last = jacobsthal[jacobsthal.size() - 1];
		int prev = jacobsthal[jacobsthal.size() - 2];
		jacobsthal.push_back(last + 2 * prev);
	}
	int previous = 0;
	for (size_t i = 2; i < jacobsthal.size(); ++i)
	{
		int current = jacobsthal[i];

		if (current >= size)
			current = size;

		for (int j = current - 1; j >= previous; --j)
		{
		   if (j >= 0 && j < size && !used[j])
			{
				order.push_back(j);
				used[j] = true;
			}
		}
		previous = current;
	}

		for (int i = 0; i < size; ++i)
		{
			if (!used[i])
			{
				order.push_back(i);
				used[i] = true;
			}
		}
	
	return order;
}
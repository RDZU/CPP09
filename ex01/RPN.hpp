/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razamora <razamora@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 18:26:51 by razamora          #+#    #+#             */
/*   Updated: 2026/06/17 18:26:51 by razamora         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef RPN_HPP
#define RPN_HPP
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <stack>
#include <cctype>
#include <limits>



class RPN
{
	private:
		std::stack<int> stack;
		char signs[4];
	public:
		RPN();
		~RPN();
		RPN(const RPN& other);
		RPN& operator=(const RPN& other);
		int execute(const std::string& input);
		long long  processOperation(char op, long long a, long long b);
		int getResult() const;
		void checkInput(const std::string& arguments);

};
std::ostream& operator<<(std::ostream& os, const RPN& rpn);

#endif // RPN_HPP
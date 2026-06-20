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
		int  processOperation(char op, int a, int b);
		int getResult() const;
		void checkInput(const std::string& arguments);

};
std::ostream& operator<<(std::ostream& os, const RPN& rpn);

#endif // RPN_HPP
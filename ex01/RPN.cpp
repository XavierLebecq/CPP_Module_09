/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 18:40:04 by xlebecq           #+#    #+#             */
/*   Updated: 2026/05/21 21:23:54 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN(){}

RPN::RPN(const RPN &obj): _stack(obj._stack){}

RPN	&RPN::operator=(const RPN &obj)
{
	if (this != &obj)
		_stack = obj._stack;
	return (*this);
}

RPN::~RPN(){}

bool	RPN::isOperator(const std::string &ope) const
{
	return (ope == "+" || ope == "-" || ope == "*" || ope == "/");
}

int	RPN::compute(int nbr1, int nbr2, const std::string &ope) const
{
	if (ope == "+")
		return (nbr1 + nbr2);
	if (ope == "-")
		return (nbr1 - nbr2);
	if (ope == "*")
		return (nbr1 * nbr2);
	if (ope == "/")
	{
		if (nbr2 == 0)
			throw std::runtime_error("Division by zero");
		return (nbr1 / nbr2);

	}
	throw std::runtime_error("invalid operator");
}

int	RPN::process(const std::string &str)
{
	std::stringstream	ss(str);
	std::string			token;

	while (ss >> token)
	{
		if (token.length() == 1 && std::isdigit(token[0]))
			_stack.push(token[0] - '0');
		else if (isOperator(token))
		{
			if (_stack.size() < 2)
				throw std::runtime_error("token < 2");

			int i = _stack.top();
			_stack.pop();
			int j = _stack.top();
			_stack.pop();
			_stack.push(compute(j,ii, token));
		}
		else
			throw std::runtime_error("invalid token");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("invalid input");
	return (_stack.top());
} 

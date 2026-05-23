/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 01:25:09 by xlebecq           #+#    #+#             */
/*   Updated: 2026/05/21 21:22:47 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include <stack>
#include <sstream>
#include <stdexcept>
#include <cctype>

class RPN
{
	private:
		std::stack<int> _stack;
		bool	isOperator(const std::string &ope) const;
		int	compute(int nbr1, int nbr2, const std::string &ope) const;
	public:
		RPN();
		RPN(const RPN &obj);
		RPN	&operator=(const RPN &obj);
		~RPN();

		int	process(const std::string &str);
};

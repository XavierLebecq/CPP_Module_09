/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 14:22:33 by xlebecq           #+#    #+#             */
/*   Updated: 2026/05/22 17:25:30 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <deque>
#include <vector>
#include <ctime>
#include <climits>
#include <algorithm>
#include <cstdlib>

template <typename Container>
bool ini(int argc, char **argv, Container &c)
{
	if (argc < 2)
		return (false);
	for (int i = 1; i < argc; ++i)
	{
		char	*end = NULL;
		long value = std::strtol(argv[i], &end, 10);
		if (value > INT_MAX || value < 0 || *end != '\0')
			return (false);
		c.push_back(value);
	}
	return true;
}
static const unsigned int Jacobsthal[] = {0, 1, 3, 5, 11, 21, 43, 85, 171, \
	341, 683, 1365, 2731, 5461, 10923, 21845, 43691, 87381, \
	174763, 349525, 699051, 1398101, 2796203, 5592405, 11184811};

template <typename Container>
void	insertNbr(Container &c, int value)
{
	typename Container::iterator	it;
	it = std::lower_bound(c.begin(), c.end(), value);
	c.insert(it, value);
}

template <typename Container>
void	merge(const Container& small, Container& big)
{
	std::vector<bool> inserted(small.size(), false);

	for (size_t k = 2; k < 25 && Jacobsthal[k] <= small.size(); k++)
	{
		size_t current = Jacobsthal[k];
		size_t previous = Jacobsthal[k - 1];

		while (current > previous)
		{
			size_t index = current - 1;

			if (index < small.size() && inserted[index] == false)
			{
				insertNbr(big, small[index]);
				inserted[index] = true;
			}
			current--;
		}
	}

	for (size_t i = 0; i < small.size(); i++)
	{
		if (inserted[i] == false)
		{
			insertNbr(big, small[i]);
			inserted[i] = true;
		}
	}
}

template <typename Container>
Container	algo(const Container &input)
{
	if (input.size() < 2)
		return (input);

	Container small, big;
	for (typename Container::size_type i = 0; i + 1 < input.size(); i += 2)
	{
		if (input[i] < input[i + 1])
		{
			small.push_back(input[i]);
			big.push_back(input[i + 1]);
		}
		else
		{
			small.push_back(input[i + 1]);
			big.push_back(input[i]);
		}
	}
	if (input.size() % 2 != 0)
		small.push_back(input[input.size() - 1]);
	big = algo(big);
	merge(small, big);
	return (big);
}

template <typename Container>
void	print(const Container &c)
{
	for(typename Container::size_type i = 0; i < c.size(); i++)
		std::cout << c[i] << " " ;
	std::cout << std::endl;
}

int main(int argc, char **argv)
{
	std::deque<int> dq;
	std::vector<int> vec;

	clock_t start_Deque = clock();

	if (!ini(argc, argv, dq))
	{
		std::cerr << "Bad initialization" << std::endl;
		return (1);
	}
	std::cout << "Before: ";
	print(dq);	
	dq = algo(dq);
	clock_t end_Deque = clock();
	std::cout << "After: ";
	print(dq);	

	clock_t start_Vec = clock();
	if (!ini(argc, argv, vec))
	{
		std::cerr << "Bad initialization" << std::endl;
		return (1);
	}
	vec = algo(vec);
	clock_t end_Vec = clock();

	double	timeDeque = static_cast<double>(end_Deque - start_Deque)
	/ CLOCKS_PER_SEC * 1000000;

	double	timeVec = static_cast<double>(end_Vec - start_Vec)
	/ CLOCKS_PER_SEC * 1000000;

	std::cout << "Time to process a range of " << dq.size() << " elements with std::deque : "
	<< timeDeque << " us" << std::endl;

	std::cout << "Time to process a range of " << vec.size() << " elements with std::vector : "
	<< timeVec << " us" << std::endl;

	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 21:29:52 by xlebecq           #+#    #+#             */
/*   Updated: 2026/05/22 11:34:19 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(){}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &obj): _data(obj._data){}

BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange &obj)
{
	if (this != &obj)
		_data = obj._data;
	return (*this);
}

BitcoinExchange::~BitcoinExchange(){}

void	BitcoinExchange::fill_map(const std::string &data)
{
	std::ifstream	in(data.c_str());
	if (!in)
	{
		std::cerr << "Error ifstream open file" << std::endl;
		return;
	}
	std::string	line;
	std::getline(in, line);
	while(std::getline(in, line))
	{
		std::stringstream	ss(line);
		std::string	date;
		std::string value; 

		getline(ss, date, ',');
		getline(ss, value);

		_data[date] = atof(value.c_str());
	}
	in.close();
}

bool	BitcoinExchange::check_date(const std::string &date)
{
	if (date.length() != 10)
		return (false);
	if (date[4] != '-' || date[7] != '-')
		return (false);

	for (int i = 0; i < 10; i++)
	{
		if (i != 4 && i != 7 && !std::isdigit(date[i]))
			return (false);
	}

	int	year, month, day;

	std::stringstream ssd(date);

	ssd >> year;
	ssd.ignore(1, '-');
	ssd >> month;
	ssd.ignore(1, '-');
	ssd >> day;

	if(!month || month > 12 || !day || day > 31)
			return(false);

	int	tab[] = {2, 4, 6, 9, 11};
	if (day > 30 && std::find(tab, tab + sizeof(tab) / sizeof(int), month)
		!= tab + sizeof(tab) / sizeof(int))
		return (false);

	if (month == 2)
	{
		if (day > 29)
			return (false);
		bool isLeap_year = (year % 4 == 0 && (year % 100 != 0 ||
			year % 400 == 0));
		if (day == 29 && !isLeap_year)
			return (false);
	}
	return (true);
}

bool	BitcoinExchange::check_value(float value)
{
	if (value < 0)
	{
		std::cerr << "Bad number(negative)" << std::endl;
		return (false);
	}
	if (value > 1000)
	{
		std::cerr << "Number too big" << std::endl;
		return (false);
	}
	return (true);
}
/*
2011-01-03 | 3
*/
void	BitcoinExchange::input(const std::string &input)
{
	std::ifstream	in(input.c_str());
	if (!in)
	{
		std::cerr << "Error ifstream open file" << std::endl;
		return;
	}
	std::string	line;
	std::getline(in, line);

	while(std::getline(in, line))
	{
		std::stringstream	ss(line);
		std::string			date;
		std::string			value;

		std::getline(ss, date, '|');
		std::getline(ss, value);

		if (date.length() > 0 && date[date.length() -1] == ' ')
			date.erase(date.length() -1);

		if (value.length() > 0 && value[0] == ' ')
			value.erase(0, 1);

		if (!check_date(date))
		{
			std::cerr << "Bad date: " << date << std::endl;
			continue;
		}

		float value_f = atof(value.c_str());
		if (!check_value(value_f))
			continue;
		std::map<std::string, float>::iterator	it;
		it = _data.lower_bound(date); 
		if (it == _data.end() || it->first!= date)
		{
			if (it == _data.begin())
			{
				std::cerr << "Error: no valid date in database for: (" << date << ")" << std::endl;
				continue;
			}
			it--;
		}	

		float result = value_f * it->second;

		std::cout << date << " => " << value << " = " << result << std::endl;
	}
	in.close();
}


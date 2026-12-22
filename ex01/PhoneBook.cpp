/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PhoneBook.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ikrozas <ikrozas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 15:48:05 by ikrozas           #+#    #+#             */
/*   Updated: 2026/12/22 15:48:07 by ikrozas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PhoneBook.hpp"
#include <cctype>
#include <iomanip>
#include <iostream>

static bool	isBlank(const std::string& str)
{
	if (str.empty())
		return (true);
	for (std::string::size_type i = 0; i < str.length(); i++)
	{
		if (!std::isspace(static_cast<unsigned char>(str[i])))
			return (false);
	}
	return (true);
}

static bool	promptField(const std::string& label, std::string& value)
{
	while (true)
	{
		std::cout << label;
		if (!std::getline(std::cin, value))
			return (false);
		if (!isBlank(value))
			return (true);
		std::cout << "Field cannot be empty. Please try again." << std::endl;
	}
}

PhoneBook::PhoneBook(void) : _count(0), _nextIndex(0)
{
}

PhoneBook::~PhoneBook(void)
{
}

std::string	PhoneBook::_formatField(const std::string& str) const
{
	if (str.length() > 10)
		return (str.substr(0, 9) + ".");
	return (str);
}

void	PhoneBook::_displayContactList(void) const
{
	std::cout << std::setw(10) << "Index" << "|"
		<< std::setw(10) << "First Name" << "|"
		<< std::setw(10) << "Last Name" << "|"
		<< std::setw(10) << "Nickname" << std::endl;
	for (int i = 0; i < this->_count; i++)
	{
		std::cout << std::setw(10) << i << "|"
			<< std::setw(10) << this->_formatField(this->_contacts[i].getFirstName()) << "|"
			<< std::setw(10) << this->_formatField(this->_contacts[i].getLastName()) << "|"
			<< std::setw(10) << this->_formatField(this->_contacts[i].getNickname()) << std::endl;
	}
}

void	PhoneBook::_displayContactDetails(int index) const
{
	std::cout << "First name: " << this->_contacts[index].getFirstName() << std::endl;
	std::cout << "Last name: " << this->_contacts[index].getLastName() << std::endl;
	std::cout << "Nickname: " << this->_contacts[index].getNickname() << std::endl;
	std::cout << "Phone number: " << this->_contacts[index].getPhoneNumber() << std::endl;
	std::cout << "Darkest secret: " << this->_contacts[index].getDarkestSecret() << std::endl;
}

void	PhoneBook::addContact(void)
{
	Contact		newContact;
	std::string	input;

	if (!promptField("First name: ", input))
		return ;
	newContact.setFirstName(input);
	if (!promptField("Last name: ", input))
		return ;
	newContact.setLastName(input);
	if (!promptField("Nickname: ", input))
		return ;
	newContact.setNickname(input);
	if (!promptField("Phone number: ", input))
		return ;
	newContact.setPhoneNumber(input);
	if (!promptField("Darkest secret: ", input))
		return ;
	newContact.setDarkestSecret(input);
	this->_contacts[this->_nextIndex] = newContact;
	this->_nextIndex = (this->_nextIndex + 1) % 8;
	if (this->_count < 8)
		this->_count++;
	std::cout << "Contact added successfully." << std::endl;
}

void	PhoneBook::searchContact(void) const
{
	std::string	input;
	int			index;

	if (this->_count == 0)
	{
		std::cout << "PhoneBook is empty." << std::endl;
		return ;
	}
	this->_displayContactList();
	std::cout << "Enter index to display: ";
	if (!std::getline(std::cin, input))
		return ;
	if (input.length() != 1 || input[0] < '0' || input[0] > '7')
	{
		std::cout << "Invalid index." << std::endl;
		return ;
	}
	index = input[0] - '0';
	if (index >= this->_count)
	{
		std::cout << "Index out of range." << std::endl;
		return ;
	}
	this->_displayContactDetails(index);
}
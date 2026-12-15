/*
*GroceryTracker.cpp
* 
* Author: Marcus Thomas
* Date: December 2026
* 
* Defines the GroceryTracker class; Reading the purchase records, counting
* each item, backing up the counts, and printing the list and histogram.
*/

#include "GroceryTracker.h"

#include <algorithm> // std::max
#include <cctype>   // std::tolower, std::toupper
#include <fstream>  // std::ifstream, std::ofstream
#include <iomanip>  // std::setw, std::left
#include <iostream> // std::cout

// Constants used only in this file
const char HISTOGRAM_SYMBOL = '*'; // One symbol is printed for each purchase
const std::size_t COLUMN_GAP = 2; // Space between the longest item name and the next column

// Reads every item in the input file and counts each one
bool GroceryTracker::loadItems(const std::string& t_inputFileName)
{
	std::ifstream inputFile(t_inputFileName);
	if (!inputFile.is_open())
	{
		return false; // main() tells the user the file could not be opened
	}

	// Start from an empty map so loading twice never double-counts
	m_itemFrequencies.clear();

	// Read one word at a time; each word is one purchased item
	std::string word;
	while (inputFile >> word)
	{
		// The first time an item appears, the map adds it with a count of 0;
		// ++ then raises the count by one for every appearance
		++m_itemFrequencies[formatItemName(word)];
	}

	return true;
}

// Write every item and its count to the backup file, such as "Potatoes 5"
bool GroceryTracker::saveFrequencies(const std::string& t_backupFileName) const
{
	std::ofstream backupFile(t_backupFileName);
	if (!backupFile.is_open())
	{
		return false; // main() warns the user, and the menu still works
	}

	for (const auto& item : m_itemFrequencies)
	{
		// item.first is the item name; item.second is its count
		backupFile << item.first << " " << item.second << "\n";
	}

	backupFile.close();
	return !backupFile.fail(); // false if anything went wrong while writing
}

// Returns how many times one item was purchased (0 if it never was)
int GroceryTracker::getFrequency(const std::string& t_itemName) const
{
	// find() looks the name up without adding it to the map
	const auto foundItem = m_itemFrequencies.find(formatItemName(t_itemName));
	if (foundItem == m_itemFrequencies.end())
	{
		return 0; // The item was not purchased today
	}
	return foundItem->second;
}

// Menu option 2: prints every item with its count, in two lined-up columns
void GroceryTracker::printFrequencies()const
{
	if (isEmpty())
	{
		std::cout << "No items were found in the input file.\n";
		return;
	}

	const int nameWidth = static_cast<int>(getLongestNameLength() + COLUMN_GAP);
	for (const auto& item : m_itemFrequencies)
	{
		std::cout << std::left << std::setw(nameWidth) << item.first << item.second << "\n";
	}
}

// Menu option 3: prints every item followed by one asterisk per purchase
void GroceryTracker::printHistogram() const
{
	if (isEmpty())
	{
		std::cout << "No items were found in the input file.\n";
		return;
	}

	const int nameWidth = static_cast<int>(getLongestNameLength() + COLUMN_GAP);
	for (const auto& item : m_itemFrequencies)
	{
		// std::string(count, symbol) builds a row of that many asterisks
		const std::string bar(static_cast<std::size_t>(item.second), HISTOGRAM_SYMBOL);
		std::cout << std::left << std::setw(nameWidth) << item.first << bar << "\n";
	}
}

// Returns true when no items have been loaded
bool GroceryTracker::isEmpty() const
{
	return m_itemFrequencies.empty();
}

// Capitalizes the first letter and lowercases the rest, so "spinach",
// "SPINACH", and "Spinach" are all counted and found as the same item
std::string GroceryTracker::formatItemName(const std::string& t_word)
{
	std::string formattedName = t_word;
	for (std::size_t i = 0; i < formattedName.length(); ++i)
	{
		// Casting to unsigned char first keeps toupper and to lower safe for any character
		const unsigned char letter = static_cast<unsigned char>(formattedName[i]);
		if (i == 0)
		{
			formattedName[i] = static_cast<char>(std::toupper(letter));
		}
		else
		{
			formattedName[i] = static_cast<char>(std::tolower(letter));
		}
	}
	return formattedName;
}

// Returns the length of the longest item name, used to line up columns
std::size_t GroceryTracker::getLongestNameLength() const
{
	std::size_t longestLength = 0;
	for (const auto& item : m_itemFrequencies)
	{
		longestLength = std::max(longestLength, item.first.length());
	}
	return longestLength;
}

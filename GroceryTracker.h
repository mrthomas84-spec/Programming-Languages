/*
* GroceryTracker.h
* 
* Author: Marcus Thomas
* Date: December 2026
* 
* Declares the GroceryTracker class. A GroceryTracker reads the store's
* purchase records and counts how many times each item was bought.
*/

#ifndef CORNERGROCER_GROCERYTRACKER_H_
#define CORNERGROCER_GROCERYTRACKER_H_

#include <cstddef> // std::size_t
#include <map>	  // std::map
#include <string> // std::string

class GroceryTracker
{
public:
	// Reads every item in the input file and counts each one.
	// Returns false if the file cannot be opened.
	bool loadItems(const std::string& t_inputFileName);

	// Writes every item and its count to a backup file, one per line.
	// Returns fasle if the file cannot be written.
	bool saveFrequencies(const std::string& t_backupFileName) const;

	// Returns how many times one item was purchased (0 if it never was).
	int getFrequency(const std::string& t_itemName) const;

	// Prints every item with its count (menu option 2).
	void printFrequencies() const;

	// Prints every item with one asterisk per purchase (menu option 3).
	void printHistogram() const;

	// Return true when no items have been loaded.
	bool isEmpty() const;

	// Puts a word in the form used for stored items: "sPINach" becomes "Spinach".
	static std::string formatItemName(const std::string& t_word);

private:
	// Each item name paired with how many times it was purchased.
	// A map keeps the names sorted from A to Z automatically.
	std::map<std::string, int> m_itemFrequencies;

	// Returns the length of the longest item name, used to line up columns.
	std::size_t getLongestNameLength() const;
};

#endif //CORNERGROCER_GROCERYTRACKER_H_

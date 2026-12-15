 /*
 * main.cpp
 * 
 * Author: Marcus Thomas
 * Date: December 2026
 * 
 * Loads the day's purchase records, backs up the counts to frequency.dat,
 * and runs the menu until the user chooses to exit.
 */

#include <cctype>	// std::isalpha
#include <cstddef>  // std::size_t
#include <exception> // std::exception
#include <iostream>  // std::cout, std::cin, std::cerr
#include <stdexcept> // std::runtime_error, std::invalid_argument, std::out_of_range
#include <string>	// std::string, std::getline, std::stoi

#include "GroceryTracker.h"

// Names of the file the program reads and the backup file it writes
const std::string INPUT_FILE_NAME = "CS210_Project_Three_Input_File.txt";
const std::string BACKUP_FILE_NAME = "frequency.dat";

// Menu option numbers
const int OPTION_FIND_ITEM = 1;
const int OPTION_LIST_ALL = 2;
const int OPTION_HISTOGRAM = 3;
const int OPTION_EXIT = 4;

// Reads one full line from the keyboard.
// Throws an exception if input has ended (for example, Ctrl+Z on Windows).
std::string readLine()
{
	std::string line;
	if (!std::getline(std::cin, line))
	{
		throw std::runtime_error("Keyboard input ended before the program finished.");
	}
	return line;
}

// Removes spaces and tabs from the beginning and end of the text
std::string trim(const std::string& t_text)
{
	const std::string whitespace = " \t\r\n";
	const std::size_t firstCharacter = t_text.find_first_not_of(whitespace);
	if (firstCharacter == std::string::npos)
	{
		return ""; // The text was empty or only spaces
	}
	const std::size_t lastCharacter = t_text.find_last_not_of(whitespace);
	return t_text.substr(firstCharacter, lastCharacter - firstCharacter + 1);
}

// Returns true when the text is a single word made only of letters
bool isWord(const std::string& t_text)
{
	if (t_text.empty())
	{
		return false;
	}
	for (const char character : t_text)
	{
		if (!std::isalpha(static_cast<unsigned char>(character)))
		{
			return false; // A digit, space, or symbol means it is not a word
		}
	}
	return true;
}

// Prints the menu choices
void displayMenu()
{
	std::cout << "\n=========== Corner Grocer Menu ===========\n";
	std::cout << "1. Look up how many times an item was purchased\n";
	std::cout << "2. List every item with its purchase count\n";
	std::cout << "3. Show purchase counts as a histogram\n";
	std::cout << "4. Exit\n";
	std::cout << "Enter your choice (1-4): ";
}

// Keep asking until the user enters a whole number from 1 to 4
int getMenuChoice()
{
	int choice = 0;
	bool isValid = false;

	while (!isValid)
	{
		const std::string userInput = trim(readLine());
		try
		{
			// std::stoi turns text into a number and throws an exception if it can't
			std::size_t charactersUsed = 0;
			choice = std::stoi(userInput, &charactersUsed);

			// Valid only if every character was used ("2.5" is not) and it is 1 to 4
			isValid = (charactersUsed == userInput.length())
				&& (choice >= OPTION_FIND_ITEM) && (choice <= OPTION_EXIT);

		}
		catch (const std::invalid_argument&)
		{
			isValid = false; // Not a number at all, such as "abc" or an empty line
		}
		catch (const std::out_of_range&)
		{
			isValid = false; // A number too large to store
		}

		if (!isValid)
		{
			std::cout << "Invalid choice. Please enter a number from 1 to 4: ";
		}		
	}

	return choice;
}

// Menu option 1: asks for an item and prints how many times it was purchased
void searchForItem(const GroceryTracker& t_tracker)
{
	std::string itemName;

	// Keep asking until the user types a single word made of letters
	while (!isWord(itemName))
	{
		std::cout << "Enter the item to look up: ";
		itemName = trim(readLine());
		if (!isWord(itemName))
		{
			std::cout << "Please enter one item name using letters only (example: Spinach).\n";
		}
	}

	const int frequency = t_tracker.getFrequency(itemName);

	// "time" for exactly 1 purchase, "times" for any other number
	const std::string timeWord = (frequency == 1) ? "time" : "times";
	std::cout << GroceryTracker::formatItemName(itemName) << " was purchased "
		<< frequency << " " << timeWord << " today.\n";
}

// Shows the menu and carries out each choice until the user picks Exit
void runMenu(const GroceryTracker& t_tracker)
{
	int choice = 0;

	while (choice != OPTION_EXIT)
	{
		displayMenu();
		choice = getMenuChoice();

		switch (choice)
		{
		case OPTION_FIND_ITEM:
			searchForItem(t_tracker);
			break;
		case OPTION_LIST_ALL:
			std::cout << "\nItems purchased today:\n";
			t_tracker.printFrequencies();
			break;
		case OPTION_HISTOGRAM:
			std::cout << "\nPurchases today (each * is one purchase):\n";
			t_tracker.printHistogram();
			break;
		default: // OPTION_EXIT: the loop ends after this
			std::cout << "\nThank you for using the Corner Grocer Item Tracker. Goodbye!\n";
			break;
		}
	}
}

int main()
{
	GroceryTracker tracker;

	// Read the day's purchase records; without them there is nothing to analyze
	if (!tracker.loadItems(INPUT_FILE_NAME))
	{
		std::cerr << "Error: could not open " << INPUT_FILE_NAME << ".\n"
			<< "Put the file in the same folder as the program, then run it again.\n";
		return 1;
	}

	if (tracker.isEmpty())
	{
		std::cout << "Warning: " << INPUT_FILE_NAME << " has no items, so every count will be 0.\n";
	}

	// Back up the counts to frequency.dat right away, before the menu appears
	if (tracker.saveFrequencies(BACKUP_FILE_NAME))
	{
		std::cout << "Item counts backed up to " << BACKUP_FILE_NAME << ".\n";
	}
	else
	{
		std::cerr << "Warning: could not write " << BACKUP_FILE_NAME
			<< ". The menu will still work.\n";
	}

	try
	{
		runMenu(tracker);
	}
	catch (const std::exception& error)
	{
		// Reach if keyboard input ends early: explain, then close cleanly
		std::cerr << "\nError: " << error.what() << " The program will now close.\n";
		return 1;
	}

	return 0;
}
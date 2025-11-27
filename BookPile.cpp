/**
* [Justin Green]
**/

#include "BookPile.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <exception>

using namespace std;

Book* BookPile::getBookPtr(int pos)
{
	Book* curPtr = headPtr;

	if (pos < 1 || pos > bookCount)
	{
		curPtr = nullptr;
	}
		
	for (int currentPosition = 1; currentPosition < pos; currentPosition++)
		curPtr = curPtr->getNext();

	return curPtr;
}

Book* BookPile::getBookBeforePtr(const string& book)
{
	Book* curPtr = headPtr;
	Book* prevPtr = nullptr;
	const size_t bookLength = book.length();


	while (curPtr != nullptr)
	{   //creation of variable to represent length of current title 
		size_t curLen = curPtr->getTitle().length();

		// If current book has a longer title, the new book should come after it.
		if (curLen > bookLength)
		{
			prevPtr = curPtr;
			curPtr = curPtr->getNext();
			continue;
		}

		//compares titles in regards to alphabetical 
		//placement if lenghts are the same
		if ((curLen == bookLength) && (curPtr->getTitle() < book))
		{
			prevPtr = curPtr;
			curPtr = curPtr->getNext();
			continue;
		}

		
		break;
	}

	return prevPtr;
}

bool BookPile::isOnlySpace(const string& book) {
	// Return true if the string contains only whitespace characters
	for (unsigned char ch : book)
	{
		if (!isspace(ch))
			return false;
	}
	return true;
}

BookPile::BookPile()
{
	headPtr = nullptr;
	bookCount = 0;
}

BookPile::BookPile(const vector<string>& newVector )
	
{
	for (int i = 0; i < newVector.size(); i++)
	{
		addBook(newVector[i]);
	
	}
		
}

void BookPile::displayPile() const
{
	Book* cur = headPtr;
	int index = 1;
	while (cur != nullptr)
	{
		cout << index << ". " << cur->getTitle() << "  (" << cur->getTitle().size() << ")" << endl;
		cur = cur->getNext();
		index++;
	}
	if (bookCount == 0)
	{
		cout << "Book pile is empty.";
	}
}

bool BookPile::addBook(const string& newBook)
{
	bool didAdd = true;
	// Validate title and ensure it does not already exist
	if ((isOnlySpace(newBook)) || (bookPosition(newBook) != -1))
	{
		didAdd = false;
	}
		
	else 
	{

		Book* newPtr = new Book(newBook);
		Book* prevPtr = getBookBeforePtr(newBook);
		    //book goes at front of pile
		if (prevPtr == nullptr)
		{
			
			newPtr->setNext(headPtr);
			headPtr = newPtr;
		}
		else
		{
			newPtr->setNext(prevPtr->getNext());
			prevPtr->setNext(newPtr);
		}

		bookCount++;
	}
	return didAdd;
}

bool BookPile::removeBook(const string& book)
{
	bool didRemove = false;
	Book* prevPtr = nullptr;
	Book* curPtr = headPtr;
	        
	while (curPtr != nullptr && curPtr->getTitle() != book)
	{
		prevPtr = curPtr;
		curPtr = curPtr->getNext();
	}
	      //book exists
	if (curPtr != nullptr)
	{        //book is first in pile
		if (prevPtr == nullptr)
		{
			headPtr = curPtr->getNext();
		}
		else
		{
			prevPtr->setNext(curPtr->getNext());
		}
		delete curPtr;
		bookCount--;
		didRemove = true;
	}
	return didRemove;
}

bool BookPile::removePosition(int pos)
{
	bool didRemove = false;
	   //validate given position
	if (pos >= 1 && pos < bookCount)
	{
		Book* prev = nullptr;
		Book* cur = headPtr;
		for (int i = 1; i < pos; i++)
		{
			prev = cur;
			cur = cur->getNext();
		}

		   //book is first in pile
		if (prev == nullptr)
		{
			headPtr = cur->getNext();
		}
			
		else
		{
			prev->setNext(cur->getNext());
		}

		delete cur;
		bookCount--;
		didRemove = true;
	}
	return didRemove;
}

int BookPile::bookPosition(const string& book) const
{
	Book* curPtr = headPtr;
	int position = 1;
	while ((curPtr != nullptr) && (curPtr->getTitle() != book))
	{
		curPtr = curPtr->getNext();
		position++;
	}

	if (curPtr == nullptr)
	{
		position = -1;
	}
	
	return position;
}

string BookPile::getPosition(int pos) const
{
	if ((pos < 1) || pos > (bookCount))
	{
		throw out_of_range("ERROR: Invalid position.");
	}

	Book* currentPtr = headPtr;
	int currentPos = 1;

	while ((currentPtr != nullptr) && (currentPos != pos))
	{
		currentPtr = currentPtr->getNext();
		currentPos++;
	}
    return currentPtr->getTitle();
}

bool BookPile::rename(const string& oldTitle, const string& newTitle)
{
	bool didRename = true;
	// Validate inputs
	if (isOnlySpace(newTitle) || bookPosition(oldTitle) == -1 || bookPosition(newTitle) != -1)
	{
		didRename = false;
	}
	else
	{
		removeBook(oldTitle);
		addBook(newTitle);
	}
	return didRename; 
}

int BookPile::size() const
{
	return bookCount;
}

void BookPile::clear()
{
	Book* cur = headPtr;
	while (cur != nullptr)
	{
		Book* toDelete = cur;
		cur = cur->getNext();
		delete toDelete;
	}
	headPtr = nullptr;
	bookCount = 0;
}

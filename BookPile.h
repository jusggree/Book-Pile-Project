/**
* [Justin Green]
**/

#ifndef BOOKPILE_H
#define BOOKPILE_H
#include "Book.h"
#include <vector>
using namespace std;





class BookPile
{
private:
	Book* headPtr = nullptr; // pointer to first book
	int bookCount = 0; // counts number of books in pile
	/**
	* finds pointer to book at given position
	* @pre none
	* @param pos- position of book to find
	* @return pointer to book at given position 
	* provided. if no book exists returns nullptr
	**/
	Book* getBookPtr(int pos);
	/**
	* finds pointer to book directly before
	* book with given title within linked chain.
	* @pre none
	* @param book- title to find
	* @return pointer of book directly in front of given entry.
	* if no book exists before then returns nullptr
	**/ 
	Book* getBookBeforePtr(const string& book);
	/**
	* tests if a given title actually
	* contains a legitimate character.
	* @pre none
	* @param book- title of book to be tested
	* @return true if title only contains blank space
	* and false if at least one non-space character exists
	**/
	bool isOnlySpace(const string& book);


public:
	BookPile();
	BookPile(const vector<string>& newVector);
    /**
	* displays books in descending order
	* within the pile
	* @pre none
	* @return VOID
	**/
	void displayPile() const;
	/**
	* adds new book to pile in correct order based
	* on length of title.
	* @pre none
	* @param newBook- the book to add.
	* @return true if book was added successfully,
	* false if not added
	**/
	bool addBook(const string& newBook);
	/**
	* removes book from pile based on 
	* given title
	* @pre none
	* @param book- book to be removed
	* @return true if book was successfully removed,
	* false if unable to be removed
	**/
	bool removeBook(const string& book);
	/**
	* removes book at given position
	* @pre none
	* @param pos- position within pile to remove book
	* @return true if successfully removed, false if not
	**/
	bool removePosition(int pos);
	/**
	* returns position of book based on title given
	* @pre none
	* @param book- book to find position of
	* @return position of given book within pile,
	* 0 if not found.
	**/
	int bookPosition(const string& book) const;
	string getPosition(int pos) const;
	/**
	* changes name of book within pile to provided new name
	* @pre none
	* @param oldTitle- title of book to be renamed
	* @param newTitle- title given for title of book to be changed to
	* @param return true if able to be renamed, false if not
	**/
	bool rename(const string& oldTitle, const string& newTitle);
	/**
	* returns total number of books in pile
	* @pre none
	* @return number of books currently in pile
	**/
	int size() const;
	void clear();

};






































































#endif

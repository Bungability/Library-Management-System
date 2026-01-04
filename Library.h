#ifndef LIBRARY_H
#define LIBRARY_H

#include "Patron.h"       
#include "LibraryItem.h"  
#include <map>
#include <iostream>
#include <string>

// Forward declaration of the LibraryItem class to avoid circular includes
// (Although we include it above, this is good practice in larger systems)
class LibraryItem;

class Library
{
private:
    // Pointers to items, allowing for polymorphism
    std::map<int, LibraryItem*> items_db; 
    
    // Storing Patron objects directly (Patron is a concrete class)
    std::map<int, Patron*> patrons_db;

    // IDs for management
    
    int current_day = 1; 
    const int LOAN_PERIOD_DAYS = 7; 

public:
    // Constructor (using default implementation is okay here)
    Library() = default;

    // Destructor (CRITICAL for cleanup of dynamically allocated items)
    ~Library(); 

    // --- Time Management ---
    void advance_day(int days); // Removed default value for maximum compatibility
    int get_current_day() const { return current_day; } // Defined inline here

    // --- Management Methods ---
    void add_item(LibraryItem* item);
    void register_patron(const std::string& name);

    // --- Transaction Methods ---
    bool process_checkout(int patron_id, int item_id);
    bool process_return(int patron_id, int item_id);
    
    // --- Display Methods ---
    void display_item(int item_id) const;

    void load_books_from_file(const std::string& filename);
};

#endif
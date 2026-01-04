#include "Book.h"
#include <iostream>

// Constructor Definition (uses initializer list from .h)
Book::Book(const std::string& title, int id, const std::string& writer, const std::string& book_number, double fee) 
    : LibraryItem(title, id), author(writer), isbn(book_number), late_fee_per_day(fee) 
{}

// Implementation of the polymorphic methods
void Book::display_details() const
{
    std::cout << "--- BOOK DETAILS ---" << std::endl;

    // Accessing inherited 'protected' members:
    std::cout << "Title: " << title << std::endl; 
    std::cout << "ID: " << item_id << std::endl;

    // Accessing 'Book' specific members:
    std::cout << "Author: " << author << std::endl;
    std::cout << "ISBN: " << isbn << std::endl;

    
    std::cout << "\nStatus: " << (is_checked_out ? "Checked Out" : "Available") << std::endl;
}

double Book::calculate_late_fee(int days_late) const {
    if (days_late <= 0) {
        return 0.0;
    }
    // Use the dynamic fee
    return days_late * late_fee_per_day; 
}
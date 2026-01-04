#include "Magazine.h"
#include <iostream>

// Constructor Definition (uses initializer list from .h)
Magazine::Magazine(std::string title, int id, int issue, std::string date) : LibraryItem(title, id), issue_number(issue), publication_date(date){}


// Implementation of the polymorphic methods
void Magazine::display_details() const
{
    std::cout << "--- MAGAZINE DETAILS ---" << std::endl;

    // Accessing inherited 'protected' members:
    std::cout << "Title: " << title << std::endl; 
    std::cout << "Issue: " << issue_number << std::endl;

    // Accessing 'Magazine' specific members:
    std::cout << "Date: " << publication_date << std::endl;


    std::cout << "\nStatus: " << (is_checked_out ? "Checked Out" : "Available") << std::endl;
}

double Magazine::calculate_late_fee(int days_late) const
{
    if (days_late <= 0) { return 0.0; }
    return days_late * 1.00; // $1.00 per day (higher fee)
}
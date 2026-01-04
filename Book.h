#ifndef BOOK_H
#define BOOK_H

#include "LibraryItem.h" 

class Book : public LibraryItem
{
private:

    std::string author;
    std::string isbn;
    double late_fee_per_day;

public:
    
    // Constructer using Member Initializer List
    Book(const std::string& title, int id, const std::string& author, const std::string& isbn, double fee);
    
    // OVERRIDES of Pure Virtual Methods
    void display_details() const override;
    double calculate_late_fee(int days_late) const override;
    std::string get_type() const override { return "Book"; }
    
};

#endif 
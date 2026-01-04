#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "LibraryItem.h"

class Magazine : public LibraryItem
{

private:

    int issue_number;
    std::string publication_date;

public:

    // Constructer using Member Initializer List
    Magazine(std::string title, int id, int issue, std::string date);
    
    // OVERRIDES of Pure Virtual Methods
    void display_details() const override;
    double calculate_late_fee(int days_late) const override;
    std::string get_type() const override { return "Magazine"; }
};

#endif
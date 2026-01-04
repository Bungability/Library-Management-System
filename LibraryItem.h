#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H
#include <iostream>
#include <string>

class LibraryItem {
protected:
    std::string title;
    int item_id;
    bool is_checked_out;

public:
    // Constructor and Destructor
    LibraryItem(std::string t, int id);
    virtual ~LibraryItem() = default;

    // Pure Virtual Functions (Stay in .h)
    virtual void display_details() const = 0;
    virtual double calculate_late_fee(int days_late) const = 0;
    virtual std::string get_type() const = 0;

    // Logic Functions
    void check_out();
    void return_item();

    // Getters and Setters
    int get_id() const;
    std::string get_title() const;
    bool checked_out_status() const;
    void set_id(int id);
};

#endif
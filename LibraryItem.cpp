#include "LibraryItem.h"

// Constructor: Explicitly link parameters to class members
LibraryItem::LibraryItem(std::string t, int id) 
    : title(t), item_id(id), is_checked_out(false) {
}

void LibraryItem::check_out() {
    is_checked_out = true;
}

void LibraryItem::return_item() {
    is_checked_out = false;
}

int LibraryItem::get_id() const {
    return item_id;
}

std::string LibraryItem::get_title() const {
    return title;
}

bool LibraryItem::checked_out_status() const {
    return is_checked_out;
}

void LibraryItem::set_id(int id) {
    this->item_id = id;
}
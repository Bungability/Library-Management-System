#include "Library.h"
#include "Book.h"
#include <iostream>
#include <algorithm>
#include <iomanip> // For better fee display
#include <fstream>
#include <sstream>

// CRITICAL DESTRUCTOR: Ensures dynamic memory is freed
Library::~Library() 
{
    // Iterate through the map and delete each dynamically allocated pointer
    for (auto const& pair : items_db) 
    {
        delete pair.second; // pair.second is the LibraryItem*
    }
    items_db.clear();
}

// --- Time Management ---

void Library::advance_day(int days) 
{
    current_day += days;
    std::cout << "\n--- Day Advanced to Day " << current_day << " ---" << std::endl;
}

// --- Management Methods ---
void Library::add_item(LibraryItem* item) 
{
    if (item == nullptr) return;

    int id = item->get_id(); // This fetches the 1000, 1001, etc.
    items_db[id] = item;     // This stores the book at that specific "shelf" in the map

    std::cout << "Added Item: " << item->get_title() << " (ID: " << id << ")" << std::endl;
}


// --- Transaction Methods ---

bool Library::process_checkout(int patron_id, int item_id) 
{
    // 1. Validation and Retrieval
    auto patron_it = patrons_db.find(patron_id);
    auto item_it = items_db.find(item_id);

    if (patron_it == patrons_db.end()) {
        std::cerr << "Error: Patron ID " << patron_id << " not found." << std::endl;
        return false;
    }
    if (item_it == items_db.end() || item_it->second->checked_out_status()) {
        std::cerr << "Error: Item ID " << item_id << " not found or is already checked out." << std::endl;
        return false;
    }
    
    // Get references to avoid re-lookup
    Patron& patron = *patron_it->second;
    LibraryItem* item = item_it->second;

    // 2. State Update
    item->check_out();
    patron.check_out_item(item_id, current_day); 

    std::cout << item->get_title() << " checked out successfully by " << patron.get_name() 
              << ". Due Day: " << current_day + LOAN_PERIOD_DAYS << std::endl;
    return true;
}

bool Library::process_return(int patron_id, int item_id) 
{
    // 1. Validation and Retrieval
    auto patron_it = patrons_db.find(patron_id);
    auto item_it = items_db.find(item_id);

    if (patron_it == patrons_db.end()) {
        std::cerr << "Error: Patron ID " << patron_id << " not found." << std::endl;
        return false;
    }
    if (item_it == items_db.end()) {
        std::cerr << "Error: Item ID " << item_id << " not found in item database." << std::endl;
        return false;
    }

    Patron& patron = *patron_it->second;
    LibraryItem* item = item_it->second;

    // 2. Retrieve Loan Details
    int checkout_day = patron.get_checkout_day_for_item(item_id);
    if (checkout_day == -1) {
        std::cerr << "Error: Item " << item_id << " was not recorded as checked out by Patron " << patron_id << "." << std::endl;
        return false;
    }
    
    // 3. Fee Calculation (Polymorphism)
    int days_overdue = current_day - (checkout_day + LOAN_PERIOD_DAYS);
    if (days_overdue < 0) days_overdue = 0;

    double late_fee = item->calculate_late_fee(days_overdue); 
    
    // Output the fee calculation clearly
    if (late_fee > 0) 
    {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n>>> Late Fee Due for " << item->get_title() 
                  << " (" << item->get_type() << ")"
                  << ": $" << late_fee << " (" << days_overdue << " days late) <<<" << std::endl;
    } 
    else 
    {
        std::cout << "Item returned on time or early. No fee charged." << std::endl;
    }

    // 4. Update States
    item->return_item();
    patron.return_item(item_id);

    std::cout << item->get_title() << " returned successfully by " << patron.get_name() << "." << std::endl;
    return true;
}

// --- Display Methods ---
void Library::display_item(int item_id) const 
{
    auto it = items_db.find(item_id);
    if (it != items_db.end()) 
    {
        // Polymorphic call: displays details specific to Book or Magazine
        it->second->display_details(); 
    } 
    else 
    {
        std::cout << "Item ID " << item_id << " not found." << std::endl;
    }
}

void Library::register_patron(const std::string& name) {
    // New: Use random number generation for IDs (500 to 9999)
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(500, 9999);
    
    int new_id = distrib(gen);

    // Ensure the ID is unique (simple check)
    while (patrons_db.count(new_id)) {
        new_id = distrib(gen);
    }
    
    // 1. Create the new Patron object dynamically
    Patron* new_patron = new Patron(name, new_id); 
    
    // 2. Insert the POINTER into the map.
    patrons_db.insert({new_id, new_patron}); 
    
    // IMPORTANT: Remove the old next_patron_id++; since we use random IDs now.
    
    std::cout << "Patron registered. ID: " << new_patron->get_id() << "\n" << std::endl; 

    
}

void Library::load_books_from_file(const std::string& filename) 
{
    std::ifstream file(filename);
    std::string line;
    int current_id = 1000; // This starts our serial numbers at 1000

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string title, author, isbn, fee_str;

        if (std::getline(ss, title, ',') &&
            std::getline(ss, author, ',') &&
            std::getline(ss, isbn, ',') &&
            std::getline(ss, fee_str, ',')) {
            
            double fee = std::stod(fee_str);
            
            // FIX: Pass current_id here instead of 0
            LibraryItem* new_book = new Book(title, current_id, author, isbn, fee);
            
            // Add to the map
            add_item(new_book);
            
            // FIX: Increment the ID so the next book isn't also 1000
            current_id++; 
        }
    }
}
#ifndef PATRON_H
#define PATRON_H

#include <vector>
#include <algorithm> 
#include <iostream> 
#include <random>

// Will hold the combined loan information
struct LoanDetail {
    int item_id;
    int checkout_day; 
};

class Patron
{
private:
    int patron_id;
    std::string name;
    
    // Stores LoanDetail structs instead of just item IDs
    std::vector<LoanDetail> checked_out_loans; 

public:
   
    Patron(std::string n, int id) : patron_id(id), name(n) {}
    
    
    void check_out_item(int item_id, int current_day) 
    {
        // Create the new loan record
        LoanDetail new_loan = {item_id, current_day};
        checked_out_loans.push_back(new_loan);
    }

    
    void return_item(int item_id) 
    {

        // Checks if the item_id inside the struct matches the target item_id.
        auto it = std::remove_if(checked_out_loans.begin(), checked_out_loans.end(),[item_id](const LoanDetail& loan) 
            {
                return loan.item_id == item_id;
            });

        if (it != checked_out_loans.end()) 
        {
            checked_out_loans.erase(it, checked_out_loans.end());
        } 
        else 
        {
             std::cerr << "Warning: Item " << item_id << " not found in patron's loan list." << std::endl;
        }
    }

    // Returns the checkout day for a specific item ID
    int get_checkout_day_for_item(int item_id) const 
    {
        for (const auto& loan : checked_out_loans) 
        {
            if (loan.item_id == item_id) 
            {
                return loan.checkout_day;
            }
        }
        return -1; // Just returning -1 or throw if the item is not found (error indicator)
    }

    // The getter must now return the list of LoanDetails
    const std::vector<LoanDetail>& get_checked_out_loans() const 
    { 
        return checked_out_loans; 
    }

    int get_id() const { return patron_id; }
    std::string get_name() const { return name; }
};

#endif
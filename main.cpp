
#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include <iostream>
#include <limits>

void clear_input() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void register_new_patron(Library& library) {
    std::string name;
    std::cout << "\nEnter Patron Name: ";
    std::getline(std::cin >> std::ws, name); // Reads entire line, including spaces
    library.register_patron(name);
}

void menu(Library& library) {
    int choice = 0;
    while (choice != 7) {
        std::cout << "\n========================================\n";
        std::cout << "           DAY " << library.get_current_day() << " - MAIN MENU\n";
        std::cout << "========================================\n";
        std::cout << "1. Register New Patron\n";
        std::cout << "2. Checkout Item\n";
        std::cout << "3. Return Item\n";
        std::cout << "4. Display Item Details\n";
        std::cout << "5. Advance Day\n";
        std::cout << "7. Exit Simulation\n";
        std::cout << "Enter choice: ";
        
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            clear_input();
            continue;
        }

        switch (choice) {
            case 1:
                register_new_patron(library);
                break;
            case 2: {
                int p_id, i_id;
                std::cout << "Enter Patron ID: "; std::cin >> p_id;
                std::cout << "Enter Item ID: "; std::cin >> i_id;
                library.process_checkout(p_id, i_id);
                break;
            }
            case 3: {
                int p_id, i_id;
                std::cout << "Enter Patron ID: "; std::cin >> p_id;
                std::cout << "Enter Item ID: "; std::cin >> i_id;
                library.process_return(p_id, i_id);
                break;
            }
            case 4: {
                int i_id;
                std::cout << "Enter Item ID: "; std::cin >> i_id;
                library.display_item(i_id);
                break;
            }
            case 5: {
                library.advance_day(1);
                std::cout << "Advanced to DAY " << library.get_current_day() << std::endl;
                break;
            }
            case 7:
                std::cout << "Exiting Library Simulation. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
        clear_input();
    }
}

int main() {
    Library central_library;
    central_library.load_books_from_file("book_data.txt");
    menu(central_library);
    return 0;
}
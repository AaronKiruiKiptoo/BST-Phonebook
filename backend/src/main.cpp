#include "BSTPhonebook.h"
#include "PerformanceTester.h"
#include <iostream>
#include <limits>

void displayMenu() {
    std::cout << "\n=== BST Phonebook Menu ===" << std::endl;
    std::cout << "1. Add Contact" << std::endl;
    std::cout << "2. Search Contact" << std::endl;
    std::cout << "3. Delete Contact" << std::endl;
    std::cout << "4. List All Contacts (In-Order)" << std::endl;
    std::cout << "5. Save to File" << std::endl;
    std::cout << "6. Load from File" << std::endl;
    std::cout << "7. Run Performance Test" << std::endl;
    std::cout << "8. Exit" << std::endl;
    std::cout << "Enter your choice: ";
}

void addContact(BSTPhonebook& phonebook) {
    std::string name, phone, email;
    
    std::cout << "Enter name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, name);
    
    std::cout << "Enter phone number: ";
    std::getline(std::cin, phone);
    
    std::cout << "Enter email (optional): ";
    std::getline(std::cin, email);
    
    Contact contact(name, phone, email);
    if (phonebook.addContact(contact)) {
        std::cout << "Contact added successfully!" << std::endl;
    } else {
        std::cout << "Contact with this name already exists!" << std::endl;
    }
}

void searchContact(BSTPhonebook& phonebook) {
    std::string name;
    
    std::cout << "Enter name to search: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, name);
    
    Contact* contact = phonebook.searchContact(name);
    if (contact != nullptr) {
        std::cout << "\nContact found:" << std::endl;
        std::cout << contact->toString() << std::endl;
    } else {
        std::cout << "Contact not found!" << std::endl;
    }
}

void deleteContact(BSTPhonebook& phonebook) {
    std::string name;
    
    std::cout << "Enter name to delete: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, name);
    
    if (phonebook.deleteContact(name)) {
        std::cout << "Contact deleted successfully!" << std::endl;
    } else {
        std::cout << "Contact not found!" << std::endl;
    }
}

void listAllContacts(BSTPhonebook& phonebook) {
    std::vector<Contact> contacts = phonebook.getAllContacts();
    
    if (contacts.empty()) {
        std::cout << "No contacts in the phonebook." << std::endl;
        return;
    }
    
    std::cout << "\n=== All Contacts (" << contacts.size() << ") ===" << std::endl;
    for (size_t i = 0; i < contacts.size(); i++) {
        std::cout << "\n[" << (i + 1) << "]" << std::endl;
        std::cout << contacts[i].toString() << std::endl;
    }
}

void saveToFile(BSTPhonebook& phonebook) {
    std::string filename;
    
    std::cout << "Enter filename to save: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, filename);
    
    if (phonebook.saveToFile(filename)) {
        std::cout << "Contacts saved successfully to " << filename << std::endl;
    } else {
        std::cout << "Failed to save contacts!" << std::endl;
    }
}

void loadFromFile(BSTPhonebook& phonebook) {
    std::string filename;
    
    std::cout << "Enter filename to load: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, filename);
    
    if (phonebook.loadFromFile(filename)) {
        std::cout << "Contacts loaded successfully from " << filename << std::endl;
        std::cout << "Total contacts: " << phonebook.getSize() << std::endl;
    } else {
        std::cout << "Failed to load contacts!" << std::endl;
    }
}

int main() {
    BSTPhonebook phonebook;
    int choice;
    
    std::cout << "Welcome to BST Phonebook!" << std::endl;
    
    while (true) {
        displayMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                addContact(phonebook);
                break;
            case 2:
                searchContact(phonebook);
                break;
            case 3:
                deleteContact(phonebook);
                break;
            case 4:
                listAllContacts(phonebook);
                break;
            case 5:
                saveToFile(phonebook);
                break;
            case 6:
                loadFromFile(phonebook);
                break;
            case 7:
                PerformanceTester::runPerformanceTest(10000);
                break;
            case 8:
                std::cout << "Goodbye!" << std::endl;
                return 0;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
    
    return 0;
}

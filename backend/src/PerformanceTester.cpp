#include "PerformanceTester.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <iomanip>

void PerformanceTester::runPerformanceTest(int numContacts) {
    std::cout << "=== BST Phonebook Performance Test ===" << std::endl;
    std::cout << "Generating " << numContacts << " random contacts..." << std::endl;
    
    // Generate random contacts
    std::vector<Contact> contacts = generateRandomContacts(numContacts);
    
    // Create BST Phonebook and add all contacts
    BSTPhonebook phonebook;
    auto bstInsertStart = std::chrono::high_resolution_clock::now();
    
    for (const auto& contact : contacts) {
        phonebook.addContact(contact);
    }
    
    auto bstInsertEnd = std::chrono::high_resolution_clock::now();
    double bstInsertTime = std::chrono::duration<double, std::milli>(bstInsertEnd - bstInsertStart).count();
    
    std::cout << "BST Insertion time for " << numContacts << " contacts: " 
              << std::fixed << std::setprecision(3) << bstInsertTime << " ms" << std::endl;
    
    // Sort vector for binary search
    std::vector<Contact> sortedContacts = contacts;
    auto vectorSortStart = std::chrono::high_resolution_clock::now();
    std::sort(sortedContacts.begin(), sortedContacts.end());
    auto vectorSortEnd = std::chrono::high_resolution_clock::now();
    double vectorSortTime = std::chrono::duration<double, std::milli>(vectorSortEnd - vectorSortStart).count();
    
    std::cout << "Vector Sort time for " << numContacts << " contacts: " 
              << std::fixed << std::setprecision(3) << vectorSortTime << " ms" << std::endl;
    
    // Generate search names (mix of existing and non-existing)
    std::vector<std::string> searchNames;
    int numSearches = 1000;
    
    for (int i = 0; i < numSearches; i++) {
        if (i < numSearches / 2) {
            // Search for existing contacts
            int randomIndex = rand() % numContacts;
            searchNames.push_back(contacts[randomIndex].getName());
        } else {
            // Search for non-existing contacts
            searchNames.push_back("NonExistent_" + std::to_string(i));
        }
    }
    
    // Test BST search time
    double bstSearchTime = testBSTSearchTime(phonebook, searchNames);
    std::cout << "BST Average search time (" << numSearches << " searches): " 
              << std::fixed << std::setprecision(6) << bstSearchTime << " ms" << std::endl;
    
    // Test Vector binary search time
    double vectorSearchTime = testVectorSearchTime(sortedContacts, searchNames);
    std::cout << "Vector Binary Search Average search time (" << numSearches << " searches): " 
              << std::fixed << std::setprecision(6) << vectorSearchTime << " ms" << std::endl;
    
    // Calculate speedup
    double speedup = vectorSearchTime / bstSearchTime;
    std::cout << "\n=== Performance Comparison ===" << std::endl;
    std::cout << "BST is " << std::fixed << std::setprecision(2) << speedup << "x ";
    if (speedup > 1) {
        std::cout << "FASTER than vector binary search" << std::endl;
    } else {
        std::cout << "SLOWER than vector binary search" << std::endl;
    }
    
    std::cout << "\nNote: Binary search on sorted vector has O(log n) complexity," << std::endl;
    std::cout << "      similar to BST, but with better cache locality." << std::endl;
}

std::vector<Contact> PerformanceTester::generateRandomContacts(int count) {
    std::vector<Contact> contacts;
    for (int i = 0; i < count; i++) {
        std::string name = generateRandomName(i);
        std::string phone = generateRandomPhone();
        std::string email = name + "@example.com";
        contacts.emplace_back(name, phone, email);
    }
    return contacts;
}

std::string PerformanceTester::generateRandomName(int index) {
    std::string firstNames[] = {"John", "Jane", "Michael", "Sarah", "David", "Emily", 
                                "Robert", "Jennifer", "William", "Lisa", "James", "Mary",
                                "Richard", "Patricia", "Joseph", "Linda", "Thomas", "Barbara"};
    std::string lastNames[] = {"Smith", "Johnson", "Williams", "Brown", "Jones", "Garcia",
                               "Miller", "Davis", "Rodriguez", "Martinez", "Hernandez", "Lopez",
                               "Gonzalez", "Wilson", "Anderson", "Thomas", "Taylor", "Moore"};
    
    int firstIdx = index % 18;
    int lastIdx = (index / 18) % 18;
    
    return firstNames[firstIdx] + " " + lastNames[lastIdx] + "_" + std::to_string(index);
}

std::string PerformanceTester::generateRandomPhone() {
    std::string phone = "+1-";
    for (int i = 0; i < 3; i++) {
        phone += std::to_string(rand() % 10);
    }
    phone += "-";
    for (int i = 0; i < 3; i++) {
        phone += std::to_string(rand() % 10);
    }
    phone += "-";
    for (int i = 0; i < 4; i++) {
        phone += std::to_string(rand() % 10);
    }
    return phone;
}

double PerformanceTester::testBSTSearchTime(BSTPhonebook& phonebook, const std::vector<std::string>& searchNames) {
    auto start = std::chrono::high_resolution_clock::now();
    
    for (const auto& name : searchNames) {
        phonebook.searchContact(name);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double totalTime = std::chrono::duration<double, std::milli>(end - start).count();
    return totalTime / searchNames.size();
}

double PerformanceTester::testVectorSearchTime(const std::vector<Contact>& contacts, const std::vector<std::string>& searchNames) {
    auto start = std::chrono::high_resolution_clock::now();
    
    for (const auto& name : searchNames) {
        binarySearchVector(contacts, name);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    double totalTime = std::chrono::duration<double, std::milli>(end - start).count();
    return totalTime / searchNames.size();
}

Contact* PerformanceTester::binarySearchVector(const std::vector<Contact>& contacts, const std::string& name) {
    int left = 0;
    int right = contacts.size() - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        Contact tempContact(name, "");
        
        if (contacts[mid] == tempContact) {
            return const_cast<Contact*>(&contacts[mid]);
        } else if (tempContact < contacts[mid]) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    
    return nullptr;
}

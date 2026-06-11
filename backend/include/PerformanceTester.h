#ifndef PERFORMANCETESTER_H
#define PERFORMANCETESTER_H

#include "BSTPhonebook.h"
#include "Contact.h"
#include <vector>
#include <chrono>
#include <string>

class PerformanceTester {
public:
    static void runPerformanceTest(int numContacts = 10000);
    
private:
    static std::vector<Contact> generateRandomContacts(int count);
    static std::string generateRandomName(int index);
    static std::string generateRandomPhone();
    static double testBSTSearchTime(BSTPhonebook& phonebook, const std::vector<std::string>& searchNames);
    static double testVectorSearchTime(const std::vector<Contact>& contacts, const std::vector<std::string>& searchNames);
    static Contact* binarySearchVector(const std::vector<Contact>& contacts, const std::string& name);
};

#endif // PERFORMANCETESTER_H

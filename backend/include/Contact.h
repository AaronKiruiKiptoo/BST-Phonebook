#ifndef CONTACT_H
#define CONTACT_H

#include <string>

class Contact {
private:
    std::string name;
    std::string phoneNumber;
    std::string email;

public:
    Contact();
    Contact(const std::string& name, const std::string& phoneNumber, const std::string& email = "");
    
    // Getters
    std::string getName() const;
    std::string getPhoneNumber() const;
    std::string getEmail() const;
    
    // Setters
    void setName(const std::string& name);
    void setPhoneNumber(const std::string& phoneNumber);
    void setEmail(const std::string& email);
    
    // Comparison operators for BST
    bool operator<(const Contact& other) const;
    bool operator==(const Contact& other) const;
    bool operator!=(const Contact& other) const;
    
    // Display
    std::string toString() const;
};

#endif // CONTACT_H

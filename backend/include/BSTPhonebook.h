#ifndef BSTPHONEBOOK_H
#define BSTPHONEBOOK_H

#include "BSTNode.h"
#include "Contact.h"
#include <vector>
#include <string>

class BSTPhonebook {
private:
    BSTNode* root;
    int size;
    
    // Helper methods for recursive operations
    BSTNode* insert(BSTNode* node, const Contact& contact);
    BSTNode* search(BSTNode* node, const std::string& name) const;
    BSTNode* remove(BSTNode* node, const std::string& name);
    BSTNode* findMin(BSTNode* node) const;
    void inOrderTraversal(BSTNode* node, std::vector<Contact>& contacts) const;
    void destroyTree(BSTNode* node);
    
public:
    BSTPhonebook();
    ~BSTPhonebook();
    
    // Main operations
    bool addContact(const Contact& contact);
    Contact* searchContact(const std::string& name);
    bool deleteContact(const std::string& name);
    std::vector<Contact> getAllContacts() const;
    
    // Utility methods
    int getSize() const;
    bool isEmpty() const;
    void clear();
    
    // File operations
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};

#endif // BSTPHONEBOOK_H

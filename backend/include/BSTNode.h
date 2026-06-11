#ifndef BSTNODE_H
#define BSTNODE_H

#include "Contact.h"

class BSTNode {
private:
    Contact contact;
    BSTNode* left;
    BSTNode* right;

public:
    BSTNode(const Contact& contact);
    
    // Getters
    Contact& getContact();
    const Contact& getContact() const;
    BSTNode* getLeft() const;
    BSTNode* getRight() const;
    
    // Setters
    void setContact(const Contact& contact);
    void setLeft(BSTNode* node);
    void setRight(BSTNode* node);
};

#endif // BSTNODE_H

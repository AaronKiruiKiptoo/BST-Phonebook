#include "BSTPhonebook.h"
#include <fstream>
#include <algorithm>

BSTNode::BSTNode(const Contact& contact) 
    : contact(contact), left(nullptr), right(nullptr) {}

Contact& BSTNode::getContact() {
    return contact;
}

const Contact& BSTNode::getContact() const {
    return contact;
}

BSTNode* BSTNode::getLeft() const {
    return left;
}

BSTNode* BSTNode::getRight() const {
    return right;
}

void BSTNode::setContact(const Contact& contact) {
    this->contact = contact;
}

void BSTNode::setLeft(BSTNode* node) {
    left = node;
}

void BSTNode::setRight(BSTNode* node) {
    right = node;
}

BSTPhonebook::BSTPhonebook() : root(nullptr), size(0) {}

BSTPhonebook::~BSTPhonebook() {
    clear();
}

void BSTPhonebook::destroyTree(BSTNode* node) {
    if (node != nullptr) {
        destroyTree(node->getLeft());
        destroyTree(node->getRight());
        delete node;
    }
}

void BSTPhonebook::clear() {
    destroyTree(root);
    root = nullptr;
    size = 0;
}

BSTNode* BSTPhonebook::insert(BSTNode* node, const Contact& contact) {
    if (node == nullptr) {
        size++;
        return new BSTNode(contact);
    }
    
    if (contact < node->getContact()) {
        node->setLeft(insert(node->getLeft(), contact));
    } else if (node->getContact() < contact) {
        node->setRight(insert(node->getRight(), contact));
    }
    // If equal, we don't add (no duplicates by name)
    
    return node;
}

bool BSTPhonebook::addContact(const Contact& contact) {
    int oldSize = size;
    root = insert(root, contact);
    return size > oldSize;
}

BSTNode* BSTPhonebook::search(BSTNode* node, const std::string& name) const {
    if (node == nullptr) {
        return nullptr;
    }
    
    Contact tempContact(name, "");
    if (tempContact < node->getContact()) {
        return search(node->getLeft(), name);
    } else if (node->getContact() < tempContact) {
        return search(node->getRight(), name);
    } else {
        return node;
    }
}

Contact* BSTPhonebook::searchContact(const std::string& name) {
    BSTNode* found = search(root, name);
    if (found != nullptr) {
        return &(found->getContact());
    }
    return nullptr;
}

BSTNode* BSTPhonebook::findMin(BSTNode* node) const {
    while (node->getLeft() != nullptr) {
        node = node->getLeft();
    }
    return node;
}

BSTNode* BSTPhonebook::remove(BSTNode* node, const std::string& name) {
    if (node == nullptr) {
        return nullptr;
    }
    
    Contact tempContact(name, "");
    if (tempContact < node->getContact()) {
        node->setLeft(remove(node->getLeft(), name));
    } else if (node->getContact() < tempContact) {
        node->setRight(remove(node->getRight(), name));
    } else {
        // Found the node to delete
        if (node->getLeft() == nullptr) {
            BSTNode* temp = node->getRight();
            delete node;
            size--;
            return temp;
        } else if (node->getRight() == nullptr) {
            BSTNode* temp = node->getLeft();
            delete node;
            size--;
            return temp;
        }
        
        // Node with two children: get inorder successor
        BSTNode* temp = findMin(node->getRight());
        node->setContact(temp->getContact());
        node->setRight(remove(node->getRight(), temp->getContact().getName()));
    }
    
    return node;
}

bool BSTPhonebook::deleteContact(const std::string& name) {
    int oldSize = size;
    root = remove(root, name);
    return size < oldSize;
}

void BSTPhonebook::inOrderTraversal(BSTNode* node, std::vector<Contact>& contacts) const {
    if (node != nullptr) {
        inOrderTraversal(node->getLeft(), contacts);
        contacts.push_back(node->getContact());
        inOrderTraversal(node->getRight(), contacts);
    }
}

std::vector<Contact> BSTPhonebook::getAllContacts() const {
    std::vector<Contact> contacts;
    inOrderTraversal(root, contacts);
    return contacts;
}

int BSTPhonebook::getSize() const {
    return size;
}

bool BSTPhonebook::isEmpty() const {
    return size == 0;
}

bool BSTPhonebook::saveToFile(const std::string& filename) const {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        return false;
    }
    
    std::vector<Contact> contacts = getAllContacts();
    for (const auto& contact : contacts) {
        outFile << contact.getName() << "|"
               << contact.getPhoneNumber() << "|"
               << contact.getEmail() << "\n";
    }
    
    outFile.close();
    return true;
}

bool BSTPhonebook::loadFromFile(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return false;
    }
    
    clear();
    std::string line;
    while (std::getline(inFile, line)) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        
        if (pos1 != std::string::npos && pos2 != std::string::npos) {
            std::string name = line.substr(0, pos1);
            std::string phone = line.substr(pos1 + 1, pos2 - pos1 - 1);
            std::string email = line.substr(pos2 + 1);
            
            Contact contact(name, phone, email);
            addContact(contact);
        }
    }
    
    inFile.close();
    return true;
}

# BST Phonebook

A Binary Search Tree (BST) based contact management system implemented in C++ with a modern HTML/CSS/JavaScript frontend. This project demonstrates the implementation of a BST data structure for efficient contact storage and retrieval, with performance comparisons against sorted vector binary search.

## Features

### Backend (C++)
- **BST Implementation**: Complete Binary Search Tree implementation for contact storage
- **Contact Management**: Add, search, delete, and list contacts in sorted order
- **File Operations**: Save and load contacts from files
- **Performance Testing**: Compare BST search performance against sorted vector binary search
- **In-Order Traversal**: Automatically maintains contacts in alphabetical order

### Frontend (HTML/CSS/JavaScript)
- **Modern UI**: Clean, responsive web interface with tabbed navigation
- **Contact Operations**: Add, search, delete, and view all contacts
- **File I/O**: Save contacts to JSON file and load from file
- **Performance Testing**: Run performance tests with configurable contact counts
- **Local Storage**: Persists contacts in browser localStorage

## Project Structure

```
BST-Phonebook/
├── backend/
│   ├── include/
│   │   ├── Contact.h           # Contact class definition
│   │   ├── BSTNode.h           # BST node class definition
│   │   ├── BSTPhonebook.h      # BST phonebook class definition
│   │   └── PerformanceTester.h # Performance testing utilities
│   ├── src/
│   │   ├── Contact.cpp         # Contact class implementation
│   │   ├── BSTPhonebook.cpp    # BST phonebook implementation
│   │   ├── PerformanceTester.cpp # Performance testing implementation
│   │   └── main.cpp            # CLI application entry point
│   ├── data/
│   │   └── contacts.txt        # Default data file
│   └── MakeLists.txt           # CMake build configuration
├── frontend/
│   ├── index.html              # Main HTML page
│   ├── css/
│   │   └── style.css           # Styling
│   └── js/
│       └── app.js              # Frontend JavaScript
├── docs/
│   └── report.md               # Project report
└── README.md                   # This file
```

## Building the C++ Backend

### Prerequisites
- C++11 or later
- CMake 3.10 or later
- Make or compatible build system

### Build Instructions

1. Navigate to the backend directory:
```bash
cd backend
```

2. Create a build directory:
```bash
mkdir build
cd build
```

3. Run CMake to configure the project:
```bash
cmake ..
```

4. Build the project:
```bash
make
```

This will create two executables:
- `phonebook_app`: Interactive CLI application
- `performance_test`: Standalone performance testing tool

## Running the C++ Application

### Interactive CLI
```bash
./phonebook_app
```

The CLI provides the following options:
1. Add Contact
2. Search Contact
3. Delete Contact
4. List All Contacts (In-Order)
5. Save to File
6. Load from File
7. Run Performance Test
8. Exit

### Performance Test
```bash
./performance_test
```

This will run a performance test comparing BST search time against sorted vector binary search on 10,000 contacts by default.

## Using the Web Frontend

### Prerequisites
- A modern web browser (Chrome, Firefox, Safari, Edge)
- A local web server (optional, for development)

### Running the Frontend

1. Open `frontend/index.html` in a web browser
2. The application will load with the following tabs:
   - **Add Contact**: Add new contacts to the phonebook
   - **Search Contact**: Search for contacts by name
   - **Delete Contact**: Remove contacts from the phonebook
   - **All Contacts**: View all contacts in sorted order
   - **Performance Test**: Run performance comparisons

### Note on Backend Integration
The current frontend implementation uses localStorage for data persistence and simulates BST functionality using JavaScript arrays. For full integration with the C++ backend, you would need to:
1. Create a web server (Node.js/Express, Flask, etc.)
2. Implement API endpoints that call the C++ backend
3. Update the frontend to make HTTP requests to the server

## Data Structures

### Binary Search Tree (BST)
The BST implementation provides:
- **Time Complexity**: O(log n) average case for search, insert, and delete
- **Space Complexity**: O(n) for storing n contacts
- **In-Order Traversal**: Automatically maintains sorted order

### Contact Structure
Each contact contains:
- Name (primary key for BST)
- Phone number
- Email (optional)

## Performance Comparison

The project includes a performance tester that compares:
- **BST Search**: O(log n) average case
- **Vector Binary Search**: O(log n) with better cache locality

Expected results:
- Both structures have similar theoretical complexity
- Vector binary search may be faster due to better memory locality
- BST provides better performance for dynamic insertions/deletions

## API Reference

### BSTPhonebook Class

```cpp
class BSTPhonebook {
public:
    BSTPhonebook();
    ~BSTPhonebook();
    
    bool addContact(const Contact& contact);
    Contact* searchContact(const std::string& name);
    bool deleteContact(const std::string& name);
    std::vector<Contact> getAllContacts() const;
    
    int getSize() const;
    bool isEmpty() const;
    void clear();
    
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};
```

### Contact Class

```cpp
class Contact {
public:
    Contact();
    Contact(const std::string& name, const std::string& phoneNumber, const std::string& email = "");
    
    std::string getName() const;
    std::string getPhoneNumber() const;
    std::string getEmail() const;
    
    void setName(const std::string& name);
    void setPhoneNumber(const std::string& phoneNumber);
    void setEmail(const std::string& email);
    
    std::string toString() const;
};
```

## File Format

Contacts are stored in a pipe-delimited format:
```
Name|PhoneNumber|Email
John Smith|+1-555-123-4567|john@example.com
Jane Doe|+1-555-987-6543|jane@example.com
```

## Future Enhancements

- [ ] Implement web server for full frontend-backend integration
- [ ] Add AVL tree or Red-Black tree for balanced BST
- [ ] Implement batch operations for bulk contact import/export
- [ ] Add contact categories and tags
- [ ] Implement search by phone number or email
- [ ] Add contact history and undo functionality
- [ ] Implement database persistence (SQLite, etc.)
- [ ] Add user authentication and multi-user support

## License

This project is provided as-is for educational purposes.

## Author

Created as a demonstration of Binary Search Tree implementation and performance analysis.

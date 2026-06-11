// BST Phonebook Frontend JavaScript
// Connected to C++ backend via Python Flask server

const API_BASE_URL = 'http://localhost:5000/api';

class BSTPhonebookFrontend {
    constructor() {
        this.contacts = [];
        this.initializeTabs();
        this.initializeEventListeners();
        this.loadContacts();
    }

    async loadContacts() {
        try {
            const response = await fetch(`${API_BASE_URL}/contacts`);
            const data = await response.json();
            if (data.success) {
                this.contacts = data.contacts;
                this.displayContacts();
            }
        } catch (error) {
            console.error('Error loading contacts:', error);
        }
    }

    initializeTabs() {
        const tabButtons = document.querySelectorAll('.tab-btn');
        const tabPanes = document.querySelectorAll('.tab-pane');

        tabButtons.forEach(button => {
            button.addEventListener('click', () => {
                const tabId = button.getAttribute('data-tab');

                tabButtons.forEach(btn => btn.classList.remove('active'));
                tabPanes.forEach(pane => pane.classList.remove('active'));

                button.classList.add('active');
                document.getElementById(tabId).classList.add('active');
            });
        });
    }

    initializeEventListeners() {
        // Add Contact Form
        document.getElementById('addContactForm').addEventListener('submit', (e) => {
            e.preventDefault();
            this.addContact();
        });

        // Search Contact
        document.getElementById('searchBtn').addEventListener('click', () => {
            this.searchContact();
        });

        // Delete Contact
        document.getElementById('deleteBtn').addEventListener('click', () => {
            this.deleteContact();
        });

        // Refresh Contacts List
        document.getElementById('refreshBtn').addEventListener('click', () => {
            this.loadContacts();
        });

        // Save to File
        document.getElementById('saveBtn').addEventListener('click', () => {
            this.saveToFile();
        });

        // Load from File
        document.getElementById('loadBtn').addEventListener('click', () => {
            this.loadFromFile();
        });

        // Performance Test
        document.getElementById('runPerformanceBtn').addEventListener('click', () => {
            this.runPerformanceTest();
        });

        // Load contacts on startup
        this.displayContacts();
    }

    async addContact() {
        const name = document.getElementById('name').value.trim();
        const phone = document.getElementById('phone').value.trim();
        const email = document.getElementById('email').value.trim();

        if (!name || !phone) {
            this.showMessage('addMessage', 'Name and phone are required!', 'error');
            return;
        }

        try {
            const response = await fetch(`${API_BASE_URL}/contacts`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ name, phone, email })
            });
            const data = await response.json();

            if (data.success) {
                this.showMessage('addMessage', data.message, 'success');
                document.getElementById('addContactForm').reset();
                this.loadContacts();
            } else {
                this.showMessage('addMessage', data.error || 'Failed to add contact', 'error');
            }
        } catch (error) {
            this.showMessage('addMessage', 'Error connecting to server', 'error');
            console.error('Error adding contact:', error);
        }
    }

    async searchContact() {
        const searchName = document.getElementById('searchName').value.trim();
        const resultDiv = document.getElementById('searchResult');

        if (!searchName) {
            resultDiv.innerHTML = '<p class="error">Please enter a name to search.</p>';
            return;
        }

        try {
            const response = await fetch(`${API_BASE_URL}/contacts/${encodeURIComponent(searchName)}`);
            const data = await response.json();

            if (data.success) {
                const contact = data.contact;
                resultDiv.innerHTML = `
                    <h3>Contact Found:</h3>
                    <p><strong>Name:</strong> ${contact.name}</p>
                    <p><strong>Phone:</strong> ${contact.phone}</p>
                    ${contact.email ? `<p><strong>Email:</strong> ${contact.email}</p>` : ''}
                `;
            } else {
                resultDiv.innerHTML = '<p class="error">Contact not found!</p>';
            }
        } catch (error) {
            resultDiv.innerHTML = '<p class="error">Error connecting to server</p>';
            console.error('Error searching contact:', error);
        }
    }

    async deleteContact() {
        const deleteName = document.getElementById('deleteName').value.trim();

        if (!deleteName) {
            this.showMessage('deleteMessage', 'Please enter a name to delete!', 'error');
            return;
        }

        try {
            const response = await fetch(`${API_BASE_URL}/contacts/${encodeURIComponent(deleteName)}`, {
                method: 'DELETE'
            });
            const data = await response.json();

            if (data.success) {
                this.showMessage('deleteMessage', data.message, 'success');
                document.getElementById('deleteName').value = '';
                this.loadContacts();
            } else {
                this.showMessage('deleteMessage', data.error || 'Contact not found', 'error');
            }
        } catch (error) {
            this.showMessage('deleteMessage', 'Error connecting to server', 'error');
            console.error('Error deleting contact:', error);
        }
    }

    displayContacts() {
        const contactsList = document.getElementById('contactsList');
        const contactCount = document.getElementById('contactCount');

        if (this.contacts.length === 0) {
            contactsList.innerHTML = '<p style="padding: 20px; text-align: center; color: #6c757d;">No contacts in the phonebook.</p>';
            contactCount.textContent = 'Total: 0 contacts';
            return;
        }

        // Sort contacts by name (in-order traversal simulation)
        const sortedContacts = [...this.contacts].sort((a, b) => a.name.localeCompare(b.name));

        contactsList.innerHTML = sortedContacts.map((contact, index) => `
            <div class="contact-item">
                <h3>${contact.name}</h3>
                <p><strong>Phone:</strong> ${contact.phone}</p>
                ${contact.email ? `<p><strong>Email:</strong> ${contact.email}</p>` : ''}
            </div>
        `).join('');

        contactCount.textContent = `Total: ${this.contacts.length} contacts`;
    }

    async saveToFile() {
        try {
            const response = await fetch(`${API_BASE_URL}/contacts/save`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ filename: 'data/contacts.txt' })
            });
            const data = await response.json();

            if (data.success) {
                alert(data.message);
            } else {
                alert(data.error || 'Failed to save contacts');
            }
        } catch (error) {
            alert('Error connecting to server');
            console.error('Error saving contacts:', error);
        }
    }

    async loadFromFile() {
        try {
            const response = await fetch(`${API_BASE_URL}/contacts/load`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ filename: 'data/contacts.txt' })
            });
            const data = await response.json();

            if (data.success) {
                alert(data.message);
                this.loadContacts();
            } else {
                alert(data.error || 'Failed to load contacts');
            }
        } catch (error) {
            alert('Error connecting to server');
            console.error('Error loading contacts:', error);
        }
    }

    async runPerformanceTest() {
        const numContacts = parseInt(document.getElementById('contactCount').value) || 10000;
        const resultsDiv = document.getElementById('performanceResults');

        resultsDiv.innerHTML = '<p>Running performance test...</p>';

        try {
            const response = await fetch(`${API_BASE_URL}/performance`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ num_contacts: numContacts })
            });
            const data = await response.json();

            if (data.success) {
                const results = data.results;
                resultsDiv.innerHTML = `
                    <h3>Performance Test Results (${numContacts} contacts)</h3>
                    <p><strong>BST Insertion time:</strong> <span class="highlight">${results.bst_insert_time || 'N/A'}</span></p>
                    <p><strong>Vector Sort time:</strong> <span class="highlight">${results.vector_sort_time || 'N/A'}</span></p>
                    <p><strong>BST Average search time:</strong> <span class="highlight">${results.bst_search_time || 'N/A'}</span></p>
                    <p><strong>Vector Binary Search Average search time:</strong> <span class="highlight">${results.vector_search_time || 'N/A'}</span></p>
                    <hr style="margin: 15px 0; border: none; border-top: 1px solid #dee2e6;">
                    <p><strong>Performance Comparison:</strong></p>
                    <p>BST is <span class="highlight">${results.speedup || 'N/A'}x</span> ${parseFloat(results.speedup || 0) > 1 ? 'FASTER' : 'SLOWER'} than vector binary search</p>
                `;
            } else {
                resultsDiv.innerHTML = `<p class="error">${data.error || 'Performance test failed'}</p>`;
            }
        } catch (error) {
            resultsDiv.innerHTML = '<p class="error">Error connecting to server</p>';
            console.error('Error running performance test:', error);
        }
    }

    binarySearch(contacts, name) {
        let left = 0;
        let right = contacts.length - 1;

        while (left <= right) {
            const mid = Math.floor((left + right) / 2);
            if (contacts[mid].name === name) {
                return contacts[mid];
            } else if (contacts[mid].name < name) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return null;
    }

    showMessage(elementId, message, type) {
        const element = document.getElementById(elementId);
        element.textContent = message;
        element.className = `message ${type}`;
        
        setTimeout(() => {
            element.textContent = '';
            element.className = 'message';
        }, 3000);
    }
}

// Initialize the application when DOM is loaded
document.addEventListener('DOMContentLoaded', () => {
    new BSTPhonebookFrontend();
});

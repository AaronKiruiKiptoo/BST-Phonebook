#!/usr/bin/env python3
"""
Flask server to connect the BST Phonebook frontend to the C++ backend.
This server provides REST API endpoints that interact with the C++ phonebook application.
"""

from flask import Flask, request, jsonify, send_from_directory
from flask_cors import CORS
import subprocess
import os
import json

app = Flask(__name__)
CORS(app)

# Configuration
BACKEND_EXECUTABLE = './build/phonebook_app'
DATA_FILE = 'data/contacts.txt'

def run_backend_command(input_commands):
    """
    Run the C++ backend with a series of commands and capture the output.
    """
    try:
        # Create input string
        input_str = '\n'.join(input_commands) + '\n'
        
        # Run the backend executable
        process = subprocess.Popen(
            [BACKEND_EXECUTABLE],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            cwd='/home/ernest-munyoki/Documents/Project/BST-Phonebook/backend'
        )
        
        stdout, stderr = process.communicate(input=input_str, timeout=10)
        
        if process.returncode != 0:
            return {'success': False, 'error': stderr}
        
        return {'success': True, 'output': stdout}
    except subprocess.TimeoutExpired:
        process.kill()
        return {'success': False, 'error': 'Command timeout'}
    except Exception as e:
        return {'success': False, 'error': str(e)}

@app.route('/')
def index():
    """Serve the frontend HTML file."""
    return send_from_directory('../frontend', 'index.html')

@app.route('/<path:path>')
def serve_static(path):
    """Serve static files (CSS, JS)."""
    return send_from_directory('../frontend', path)

@app.route('/api/contacts', methods=['POST'])
def add_contact():
    """Add a new contact."""
    data = request.json
    name = data.get('name')
    phone = data.get('phone')
    email = data.get('email', '')
    
    if not name or not phone:
        return jsonify({'success': False, 'error': 'Name and phone are required'}), 400
    
    commands = [
        '1',  # Add Contact
        name,
        phone,
        email,
        '8'   # Exit
    ]
    
    result = run_backend_command(commands)
    
    if result['success']:
        if 'added successfully' in result['output']:
            return jsonify({'success': True, 'message': 'Contact added successfully'})
        else:
            return jsonify({'success': False, 'error': 'Failed to add contact'}), 400
    else:
        return jsonify({'success': False, 'error': result['error']}), 500

@app.route('/api/contacts/<name>', methods=['GET'])
def search_contact(name):
    """Search for a contact by name."""
    commands = [
        '2',  # Search Contact
        name,
        '8'   # Exit
    ]
    
    result = run_backend_command(commands)
    
    if result['success']:
        if 'Contact found:' in result['output']:
            # Parse the contact information from output
            lines = result['output'].split('\n')
            contact_data = {}
            for line in lines:
                if 'Name:' in line:
                    contact_data['name'] = line.split('Name:')[1].strip()
                elif 'Phone:' in line:
                    contact_data['phone'] = line.split('Phone:')[1].strip()
                elif 'Email:' in line:
                    contact_data['email'] = line.split('Email:')[1].strip()
            
            return jsonify({'success': True, 'contact': contact_data})
        else:
            return jsonify({'success': False, 'error': 'Contact not found'}), 404
    else:
        return jsonify({'success': False, 'error': result['error']}), 500

@app.route('/api/contacts/<name>', methods=['DELETE'])
def delete_contact(name):
    """Delete a contact by name."""
    commands = [
        '3',  # Delete Contact
        name,
        '8'   # Exit
    ]
    
    result = run_backend_command(commands)
    
    if result['success']:
        if 'deleted successfully' in result['output']:
            return jsonify({'success': True, 'message': 'Contact deleted successfully'})
        else:
            return jsonify({'success': False, 'error': 'Contact not found'}), 404
    else:
        return jsonify({'success': False, 'error': result['error']}), 500

@app.route('/api/contacts', methods=['GET'])
def list_contacts():
    """List all contacts in sorted order."""
    commands = [
        '4',  # List All Contacts
        '8'   # Exit
    ]
    
    result = run_backend_command(commands)
    
    if result['success']:
        contacts = []
        lines = result['output'].split('\n')
        
        current_contact = {}
        for line in lines:
            if '[' in line and ']' in line:
                if current_contact:
                    contacts.append(current_contact)
                current_contact = {}
            elif 'Name:' in line:
                current_contact['name'] = line.split('Name:')[1].strip()
            elif 'Phone:' in line:
                current_contact['phone'] = line.split('Phone:')[1].strip()
            elif 'Email:' in line:
                current_contact['email'] = line.split('Email:')[1].strip()
        
        if current_contact:
            contacts.append(current_contact)
        
        return jsonify({'success': True, 'contacts': contacts})
    else:
        return jsonify({'success': False, 'error': result['error']}), 500

@app.route('/api/contacts/save', methods=['POST'])
def save_contacts():
    """Save contacts to file."""
    data = request.json
    filename = data.get('filename', 'data/contacts.txt')
    
    commands = [
        '5',  # Save to File
        filename,
        '8'   # Exit
    ]
    
    result = run_backend_command(commands)
    
    if result['success']:
        if 'saved successfully' in result['output']:
            return jsonify({'success': True, 'message': 'Contacts saved successfully'})
        else:
            return jsonify({'success': False, 'error': 'Failed to save contacts'}), 400
    else:
        return jsonify({'success': False, 'error': result['error']}), 500

@app.route('/api/contacts/load', methods=['POST'])
def load_contacts():
    """Load contacts from file."""
    data = request.json
    filename = data.get('filename', 'data/contacts.txt')
    
    commands = [
        '6',  # Load from File
        filename,
        '8'   # Exit
    ]
    
    result = run_backend_command(commands)
    
    if result['success']:
        if 'loaded successfully' in result['output']:
            return jsonify({'success': True, 'message': 'Contacts loaded successfully'})
        else:
            return jsonify({'success': False, 'error': 'Failed to load contacts'}), 400
    else:
        return jsonify({'success': False, 'error': result['error']}), 500

@app.route('/api/performance', methods=['POST'])
def run_performance_test():
    """Run performance test."""
    data = request.json
    num_contacts = data.get('num_contacts', 10000)
    
    commands = [
        '7',  # Run Performance Test
        '8'   # Exit
    ]
    
    result = run_backend_command(commands)
    
    if result['success']:
        # Parse performance results from output
        output = result['output']
        performance_data = {}
        
        for line in output.split('\n'):
            if 'BST Insertion time' in line:
                performance_data['bst_insert_time'] = line.split(':')[1].strip()
            elif 'Vector Sort time' in line:
                performance_data['vector_sort_time'] = line.split(':')[1].strip()
            elif 'BST Average search time' in line:
                performance_data['bst_search_time'] = line.split(':')[1].strip()
            elif 'Vector Binary Search Average search time' in line:
                performance_data['vector_search_time'] = line.split(':')[1].strip()
            elif 'BST is' in line and 'x' in line:
                performance_data['speedup'] = line.split('is')[1].split('x')[0].strip()
        
        return jsonify({'success': True, 'results': performance_data, 'raw_output': output})
    else:
        return jsonify({'success': False, 'error': result['error']}), 500

if __name__ == '__main__':
    app.run(debug=True, port=5000)

#include <iostream>
#include <string>
using namespace std;

class Contact {
public:
    int id;
    string name;
    string phone;

    void input(int newId) {
        id = newId;
        cin.ignore(); // clear buffer before getline
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Phone Number: ";
        getline(cin, phone);
    }

    void display() const {
        cout << "ID: " << id << " | Name: " << name << " | Phone: " << phone << "\n";
    }
};

int main() {
    const int MAX = 100; // up to 100 contacts
    Contact contacts[MAX];
    int count = 0;
    int nextId = 1; // start IDs from 1
    int choice;

    do {
        cout << "\n===== CONTACT BOOK =====\n";
        cout << "1. Add Contact\n";
        cout << "2. View Contacts\n";
        cout << "3. Modify Contact\n";
        cout << "4. Delete Contact\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: // Add
                if (count < MAX) {
                    cout << "\nAdding new contact...\n";
                    contacts[count].input(nextId++);
                    count++;
                    cout << "Contact added successfully!\n";
                } else {
                    cout << "Contact list full!\n";
                }
                break;

            case 2: // View
                if (count == 0) {
                    cout << "No contacts to display.\n";
                } else {
                    cout << "\n--- CONTACT LIST ---\n";
                    for (int i = 0; i < count; i++) {
                        contacts[i].display();
                    }
                }
                break;

            case 3: { // Modify
                if (count == 0) {
                    cout << "No contacts to modify.\n";
                    break;
                }
                int id;
                cout << "Enter ID of contact to modify: ";
                cin >> id;
                bool found = false;
                for (int i = 0; i < count; i++) {
                    if (contacts[i].id == id) {
                        cout << "Enter new details:\n";
                        contacts[i].input(id);
                        cout << "Contact updated successfully!\n";
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "No contact found with ID " << id << ".\n";
                break;
            }

            case 4: { // Delete
                if (count == 0) {
                    cout << "No contacts to delete.\n";
                    break;
                }
                int id;
                cout << "Enter ID of contact to delete: ";
                cin >> id;
                bool found = false;
                for (int i = 0; i < count; i++) {
                    if (contacts[i].id == id) {
                        // shift left to delete
                        for (int j = i; j < count - 1; j++) {
                            contacts[j] = contacts[j + 1];
                        }
                        count--;
                        cout << "Contact deleted successfully!\n";
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "No contact found with ID " << id << ".\n";
                break;
            }

            case 0:
                cout << "Exiting Contact Book. Goodbye.\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}

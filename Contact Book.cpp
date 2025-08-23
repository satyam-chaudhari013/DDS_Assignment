#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
    Contact* next;
};

Contact* head = nullptr;

Contact* createContact(string name, string phone, string email) {
    Contact* newContact = new Contact{name, phone, email, nullptr};
    return newContact;
}

void insertSorted(Contact* newContact) {
    if (!head || newContact->name < head->name) {
        newContact->next = head;
        head = newContact;
        return;
    }

    Contact* current = head;
    while (current->next && current->next->name < newContact->name) {
        current = current->next;
    }

    newContact->next = current->next;
    current->next = newContact;
}

void addContact() {
    string name, phone, email;
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Phone: ";
    getline(cin, phone);
    cout << "Enter Email: ";
    getline(cin, email);

    Contact* newContact = createContact(name, phone, email);
    insertSorted(newContact);
    cout << "Contact added successfully.\n";
}

void displayContacts() {
    if (!head) {
        cout << "No contacts found.\n";
        return;
    }

    cout << "\n--- Contact List ---\n";
    cout << left << setw(20) << "Name" << setw(15) << "Phone" << setw(25) << "Email" << "\n";
    cout << string(60, '-') << "\n";

    Contact* temp = head;
    while (temp) {
        cout << setw(20) << temp->name << setw(15) << temp->phone << setw(25) << temp->email << "\n";
        temp = temp->next;
    }
}

void searchContact() {
    string keyword;
    cin.ignore();
    cout << "Enter name to search: ";
    getline(cin, keyword);

    Contact* temp = head;
    bool found = false;
    while (temp) {
        if (temp->name.find(keyword) != string::npos) {
            cout << "Found: " << temp->name << " | " << temp->phone << " | " << temp->email << "\n";
            found = true;
        }
        temp = temp->next;
    }

    if (!found) cout << "No contact found with that name.\n";
}

void updateContact() {
    string name;
    cin.ignore();
    cout << "Enter the name of contact to update: ";
    getline(cin, name);

    Contact* temp = head;
    while (temp) {
        if (temp->name == name) {
            cout << "Enter new phone: ";
            getline(cin, temp->phone);
            cout << "Enter new email: ";
            getline(cin, temp->email);
            cout << "Contact updated successfully.\n";
            return;
        }
        temp = temp->next;
    }

    cout << "Contact not found.\n";
}

void deleteContact() {
    string name;
    cin.ignore();
    cout << "Enter name to delete: ";
    getline(cin, name);

    Contact* temp = head;
    Contact* prev = nullptr;

    while (temp) {
        if (temp->name == name) {
            if (prev)
                prev->next = temp->next;
            else
                head = temp->next;

            delete temp;
            cout << "Contact deleted.\n";
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    cout << "Contact not found.\n";
}

void saveToFile() {
    ofstream out("contacts.txt");
    Contact* temp = head;
    while (temp) {
        out << temp->name << "|" << temp->phone << "|" << temp->email << "\n";
        temp = temp->next;
    }
    out.close();
}

void loadFromFile() {
    ifstream in("contacts.txt");
    string line;

    while (getline(in, line)) {
        size_t pos1 = line.find("|");
        size_t pos2 = line.rfind("|");

        string name = line.substr(0, pos1);
        string phone = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string email = line.substr(pos2 + 1);

        Contact* newContact = createContact(name, phone, email);
        insertSorted(newContact);
    }
    in.close();
}

int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n===== Contact Book =====\n";
        cout << "1. Add Contact\n";
        cout << "2. View Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Update Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Exit (Save to File)\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchContact(); break;
            case 4: updateContact(); break;
            case 5: deleteContact(); break;
            case 6: saveToFile(); cout << "Contacts saved. Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while(choice != 6);

    return 0;
}

# include <iostream>
# include <windows.h>
using namespace std;

struct Contact {
    string Name;
    string PhoneNumber;
    Contact* Left = nullptr;
    Contact* Right = nullptr;

    void ShowInfo() {
        cout << "- Contact name: " << Name << endl;
        cout << "  Contact phone number: " << PhoneNumber << endl << endl;
    }
};  


Contact* Add(Contact* root, Contact* NewContact) {
    if (root == nullptr) return NewContact;
    
    if (NewContact->Name < root->Name) 
    root->Left = Add(root->Left, NewContact);
    else if (NewContact->Name > root->Name)
    root->Right = Add(root->Right, NewContact);
    
    return root;
}


Contact* Delete(Contact* root, string key, bool& found) {
    if (root == nullptr) {
        found = false;
        return root;
    }
    
    else if (key < root->Name) 
    root->Left = Delete(root->Left, key, found);
    
    else if (key > root->Name)
    root->Right = Delete(root->Right, key, found);
    
    else {
        found = true;
        
        if (root->Left == nullptr && root->Right == nullptr) {
            delete root;
            return nullptr;
        }
        
        else if (root->Left == nullptr || root->Right == nullptr) {
            Contact* replace;
            
            if (root->Left != nullptr) replace = root->Left;  
            else replace = root->Right;
            
            delete root;
            return replace;
        }
        
        else {
            Contact* parent = root;
            Contact* replace = root->Right;

            while (replace->Left != nullptr) {
                parent = replace;
                replace = replace->Left;
            }

            root->Name = replace->Name;
            root->PhoneNumber = replace->PhoneNumber;

            if (parent->Left == replace) {
                parent->Left = replace->Right;
            } else {
                parent->Right = replace->Right;
            }
            
            delete replace;
        }
    }
    
    return root;
}


bool Search(Contact* root, string key, bool By) { 
    if (root == nullptr) return false;
    
    if (By) { 
        if (key < root->Name) 
        return Search(root->Left, key, true);
        else if (key > root->Name)
        return Search(root->Right, key, true);
        else {
            root->ShowInfo();
            return true;
        }
    }
    else {
        if (Search(root->Left, key, false)) {
            return true;
        }
        
        if (root->PhoneNumber == key) {
            root->ShowInfo();
            return true;
        }
        
        return Search(root->Right, key, false);
    }
}


void ShowAll(Contact* root) {
    if (root == nullptr) return;
    
    ShowAll(root->Left);
    root->ShowInfo();
    ShowAll(root->Right);
}


void DeleteAll(Contact* root) {
    if (root == nullptr) return;
    
    DeleteAll(root->Left);
    DeleteAll(root->Right);    
    delete root;
}


int main() {
    Contact* root = nullptr;
    
    while (true) {
        system("cls");
        cout << "1. Add a new contact" << endl;
        cout << "2. Delete a contact" << endl;
        cout << "3. Search contacts" << endl;
        cout << "4. Show all contacts" << endl;
        cout << "5. Exit" << endl; 
        
        string Entry;
        cin >> Entry;

        if (Entry == "1") {
            system("cls");
            Contact* NewContact = new Contact;
            cout << "Please enter the required information" << endl;
            cout << " Contact name: ";
            cin.ignore();
            getline(cin, NewContact->Name);
            cout << " Contact phone number: ";
            getline(cin, NewContact->PhoneNumber);
            
            cout << "Please wait..." << endl;
            if (Search(root, NewContact->Name, true)) {
                cout << "This name already exists" << endl;
                Sleep(4000);
                delete NewContact;
            }
            else if (Search(root, NewContact->PhoneNumber, false)) {
                cout << "This phone number already exists" << endl;
                Sleep(4000);
                delete NewContact;
            }
            else if (NewContact->Name.empty()) { 
                cout << "Name cannot be empty"; 
                delete NewContact; 
                Sleep(2000); 
            }
            else if (NewContact->PhoneNumber.empty()) { 
                cout << "Phone number cannot be empty"; 
                delete NewContact; 
                Sleep(2000); 
            }
            else {
                root = Add(root, NewContact);
                cout << "-- New contact added successfully --" << endl;
                Sleep(2000);
            }
        }

        else if (Entry == "2") {
            system("cls");
            if (root == nullptr) {cout << "There are no contacts to delete"; Sleep(2000);}
            else {
                string key;;
                bool found = false;
                cout << "Enter the contact name: ";
                cin.ignore();
                getline(cin, key);
                root = Delete(root, key, found);
                if (found) {cout << "Contact deleted successfully" << endl; Sleep(2000);}
                else {cout << "Contact not found" << endl; Sleep(2000);}
            }
        }

        else if (Entry == "3") {
            system("cls");
            if (root == nullptr) {cout << "There are no contacts to search"; Sleep(2000);} 
            else {
                cout << "Do you want to search by name or phone number?" << endl;
                cout << " 1. Name\n 2. Phone number" << endl;
                
                string order;
                while (true) {
                    cin >> order;
                    if (order == "1" || order == "2") break;
                    else cout << "Please enter 1 or 2: " << endl;
                }
                
                string str;
                bool flag;
                if (order == "1") {
                    cout << "Please enter the contact name:" << endl;
                    cin.ignore();
                    getline(cin, str);
                    flag = Search(root, str, true);
                    if (!flag) {cout << "Contact not found" << endl; Sleep(2000);}
                    else {
                        cout << endl << "Press Enter to return to the menu";
                        cin.get();
                    }
                }
                else {
                    cout << "Please enter the contact phone number:" << endl;
                    cin.ignore();
                    getline(cin, str);
                    flag = Search(root, str, false);
                    if (!flag) {cout << "Contact not found" << endl; Sleep(2000);}
                    else {
                        cout << endl << "Press Enter to return to the menu";
                        cin.get();
                    }
                }
            }
        }

        else if (Entry == "4") {
            system("cls");
            if (root != nullptr) {
                ShowAll(root);
                cin.ignore();
                cout << endl << "Press Enter to return to the menu";
                cin.get();
            }    
            else {cout << "There are no contacts to show"; Sleep(2000);}
        }
        
        else if (Entry == "5") {
            DeleteAll(root);
            break;
        }
        
        else {
            system("cls");
            cout << "Invalid Entry. Please try again" << endl;
            Sleep(1500);
        }
    }
}
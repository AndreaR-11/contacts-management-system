// DSA(FINAL_PROJECT.cpp : Defines the entry point for the console application.
//
#include "stdafx.h"
#include<iostream>
using namespace std;

class Contact
{
public:
    char name[100];
    int phoneNumber;

    Contact(const char* n, int num) : phoneNumber(num) 
	{
        strncpy(name, n, sizeof(name));
        name[sizeof(name) - 1] = '\0'; // Ensure null-termination
    }
};

class TreeNode {
public:
    Contact data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(const Contact& contact) : data(contact), left(nullptr), right(nullptr) {}
};

class PhoneContacts {
public:
    TreeNode* root;

    bool isEmpty(TreeNode* node) {
        return node == nullptr;
    }

	TreeNode* getRoot()
	{
		return root;
	}
    void insert(TreeNode*& node, const Contact& contact) {
        if (node == nullptr) {
            node = new TreeNode(contact);
        } else {
            if (strcmp(contact.name, node->data.name) < 0) {
                insert(node->left, contact);
            } else if (strcmp(contact.name, node->data.name) > 0) {
                insert(node->right, contact);
            }
        }
    }

    bool search(TreeNode* node, const char* name) {
        if (node == nullptr) {
            return false;
        }

        if (strcmp(name, node->data.name) < 0) {
            return search(node->left, name);
        } else if (strcmp(name, node->data.name) > 0) {
            return search(node->right, name);
        } else 
		{
		cout << "Contact found!\n";
        cout << "Name: " << node->data.name << ", Phone: " << node->data.phoneNumber << endl;
            return true; // Found the contact
        }
    }

    TreeNode* findMin(TreeNode* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    TreeNode* remove(TreeNode* node, const char* name) {
        if (node == nullptr) {
            return node;
        }

        if (strcmp(name, node->data.name) < 0) {
            node->left = remove(node->left, name);
        } else if (strcmp(name, node->data.name) > 0) {
            node->right = remove(node->right, name);
        } else {
            // Node with only one child or no child
            if (node->left == nullptr) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }

            // Node with two children, get the inorder successor (smallest
            // in the right subtree)
            TreeNode* temp = findMin(node->right);

            // Copy the inorder successor's content to this node
            node->data = temp->data;

            // Delete the inorder successor
            node->right = remove(node->right, temp->data.name);
        }
		cout<<"Contact removed!";
        return node;
    }

    void preorderTraversal(TreeNode* node) 
	{
        if (node != nullptr) {
            cout << "Name: " << node->data.name << ", Phone: " << node->data.phoneNumber << endl;
            preorderTraversal(node->left);
            preorderTraversal(node->right);
        }
    }

public:
    PhoneContacts() : root(nullptr) {}

    bool isEmpty() {
        return isEmpty(root);
    }

    void insert(const Contact& contact) {
        insert(root, contact);
    }

    bool search(const char* name) {
        return search(root, name);
    }

    void remove(const char* name) {
        root = remove(root, name);
    }

    void displayAllContacts() {
        preorderTraversal(root);
    }

};


  

int _tmain(int argc, _TCHAR* argv[])
{
	PhoneContacts phoneBook;

    while (true) {
        
		cout << "-------Options:-------\n";
        cout << "1. Add contact\n";
        cout << "2. Remove contact\n";
        cout << "3. Search contact\n";
        cout << "4. Display all contacts\n";
        cout << "5. Exit\n";
        int choice;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                char name[100];
                int phoneNumber;
                cout << "Enter contact name: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.getline(name, sizeof(name));
                cout << "Enter phone number: ";
                cin >> phoneNumber;
                phoneBook.insert(Contact(name, phoneNumber));
                break;
            }
            case 2: {
                char name[100];
                cout << "Enter contact name to remove: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.getline(name, sizeof(name));
                phoneBook.remove(name);
                break;
            }
            case 3: {
                char name[100];
               cout << "Enter contact name to search: ";
               cin.ignore(numeric_limits<streamsize>::max(), '\n');
               cin.getline(name, sizeof(name));
                if (phoneBook.search(name)) {
                    ;
                } else {
                    cout << "Contact not found.\n";
                }
                break;
            }
            case 4:
                cout << "Displaying all contacts:\n";
				phoneBook.displayAllContacts();
                break;
            case 5:
                cout << "Exiting program.\n";
				default:
                cout << "Invalid choice. Please enter a valid option.\n";
        
        }
    }

	
	system("pause");
	return 0;
}



#include <iostream> 
#include <string> 
#include <fstream> 
#include <cstdlib>
#include <iomanip> 
#include "VendingMachine.h" 
#include "BinaryTree.h"
#include "Item.h"
#include "Functions.h"
using namespace std;

int main()
{
	// Open Inventory File
	ifstream file("GroceryItems.txt");
	// Check if file opened successfully
	if (!file)
	{
		cout << "Error reading file..";
		return 1;
	}
	// Maximum number of items that vending machine can hold
	const int MAX_ITEMS = 100;
	VendingMachine* items = new VendingMachine[MAX_ITEMS];
	int count = 0;
	// Variables used while reading file data
	string name, description;
	int id;
	float price;
	// Binary Tree for fast searching
	BinaryTree tree;
	// Read inventory data from file
	while (getline(file, name) && count < MAX_ITEMS)
	{
		file >> id;
		file >> price;
		file.ignore();
		getline(file, description);
		// Store information in array
		items[count].setItemName(name);
		items[count].setID(id);
		items[count].setPrice(price);
		items[count].setItemDescription(description);
		// Insert item into binary search tree
		tree.insert(items[count]);

		count++;
	}

	file.close();

	char choice;
	char ReUseMenu;
	// Main Menu Loop
	do
	{
		clearScreen();
		// Display Menu Options
		cout << "-------------------------------";
		cout << "\nWelcome To Our Vending Machine\n";
		cout << "-------------------------------";
		cout << "\nSearch by: \n";
		cout << "\nA. Current List Order\nB. Name\nC. ID\nD. Price\nE. Edit Item"
			 << "\nF. Add Item\nG. Remove Item\nH. Purchase Items\nI. Child Class";
		cout << "\n\nEnter Your Choice: " << endl;
		cin >> choice;

		switch (choice)
		{
			// Display all items in tree order
		case 'A':
		case 'a':
		{
			cout << "\n===== Current List =====";
			tree.showListOrder();
			break;
		}
		// Search by Name
		case 'B':
		case 'b':
		{
			string key2;
			cout << "\nEnter name: ";
			cout << "\nEx: Apple, Banana";
			cout << "\nType Your Response Here: ";
			cin.ignore();
			getline(cin, key2);
			// Sort items before performing binary search
			insertionSort(items, count);
			int index = binarySearch_Name(items, count, key2);

			if (index != -1)
			{
				cout << "\nItem Found: ";
				displayInfo(items[index]);
			}
			else
			{
				cout << "\nItem Not Found!";
			}
			break;
		}
		// Search for item by ID using binary tree
		case 'C':
		case 'c':
		{
			int key1;
			cout << "\nEnter ID Number of Item: ";
			cout << "\nEx: 1,2,3 until 50";
			cout << "\nType Your Response Here: "; cin >> key1;
			
			VendingMachine* item = tree.search(key1);

			if (item != nullptr)
			{
				cout << "\nItem Found: ";
				displayInfo(*item);
			}
			else
			{
				cout << "\nItem Not Found!";
			}
			break;
		}
		// Search for item by price
		case 'D':
		case 'd':
		{
			float key3;
			cout << "\nEnter Price of Item: ";
			cout << "\nThis Machine Increments In .25";
			cout << "\nEx: 0.25, 0.50, 0.75, etc.";
			cout << "\nType Your Response Here: "; cin >> key3;
			// Sort items by price before binary search
			insertionSort_Price(items, count);
			int index = binarySearch_Price(items, count, key3);

			if (index != -1)
			{
				cout << "\nItem Found: ";
				displayInfo(items[index]);
			}
			else
			{
				cout << "\nItem Not Found!";
			}
			break;
		}
		// Edit an existing item's information
		case 'E':
		case 'e':
		{
			int editID;
			cout << "Enter ID to edit: ";
			cin >> editID;

			int index = findItemID(items, count, editID);

			if (index != -1)
			{
				// Displays Current Information
				cout << "\nCurrent Info: ";
				displayInfo(items[index]);

				string newItemName;
				float newItemPrice;
				string newItemDescription;

				cout << "\nEnter New Name: ";
				cin.ignore();
				getline(cin, newItemName);

				cout << "\nEnter New Price: ";
				cin >> newItemPrice;
				// Prevent same prices
				bool samePrice = false;

				for (int i = 0; i < count; i++)
				{
					if (i != index && items[i].getPrice() == newItemPrice)
					{
						samePrice = true;
						break;
					}
				}

				if (samePrice)
				{
					cout << "Another item already has that same price!";
					break;
				}

				cout << "\nEnter New Description For Item: ";
				cin.ignore();
				getline(cin, newItemDescription);
				// Remove old version
				tree.remove(editID);
				// Update item information
				items[index].setItemName(newItemName);
				items[index].setPrice(newItemPrice);
				items[index].setItemDescription(newItemDescription);
				// Re-insert updated item
				tree.insert(items[index]);

				cout << "\nUpdated Information: ";
				displayInfo(items[index]);
				// Save changes to file
				saveToFile(items, count);

				cout << "\nItem Successfully Updated!";
			}
			else
			{
				cout << "Item Not Found!";
			}
			break;
		}
		// Add New Items to inventory
		case 'F':
		case 'f':
		{
			if (count >= MAX_ITEMS)
			{
				cout << "\nInventory Full!";
				break;
			}

			string newName;
			int newID;
			float newPrice;
			string newDescription;

			cin.ignore();

			cout << "Enter New Item Name: ";
			getline(cin, newName);

			cout << "Enter New ID: ";
			cin >> newID;
			//  Validate ID
			if (newID <= 0)
			{
				cout << "\nInvalid ID!";
				break;
			}
			// Prevent same ID
			if (tree.search(newID) != nullptr)
			{
				cout << "Same ID Already Exists!";
				break;
			}

			cout << "Enter New Price For Item: ";
			cin >> newPrice;
			// Validate Price
			if (newPrice < 0)
			{
				cout << "\nPrice cannot be negative..";
				break;
			}
			// Prevent same price
			bool samePrice = false;

			for (int i = 0; i < count; i++)
			{
				if (items[i].getPrice() == newPrice)
				{
					samePrice = true;
					break;
				}
			}

			if (samePrice)
			{
				cout << "\nAnother item already has that same price..";
				break;
			}

			cin.ignore();

			cout << "Enter Description For Item: ";
			getline(cin, newDescription);
			// Store new item
			items[count].setItemName(newName);
			items[count].setID(newID);
			items[count].setPrice(newPrice);
			items[count].setItemDescription(newDescription);
			// Add to tree
			tree.insert(items[count]);

			count++;
			// Save updated inventory
			saveToFile(items, count);

			cout << "Item Successfully Added!";

			break;
		}
		// Remove Item from Inventory
		case 'G':
		case 'g':
		{
			int removeItem;

			cout << "\n===== Current List =====";
			tree.showListOrder();

			cout << "\n\nEnter ID of item to delete: ";
			cin >> removeItem;
			// Verify item exists
			if (tree.search(removeItem) == nullptr)
			{
				cout << "\nItem Not Found!";
				break;
			}
			// Remove from tree
			tree.remove(removeItem);

			int index = findItemID(items, count, removeItem);

			if (index != -1)
			{
				// Shift items to left
				for (int i = index; i < count - 1; i++)
				{
					items[i] = items[i + 1];
				}

				count--;
				// Save updated inventory
				saveToFile(items, count);

				cout << "\nItem Successfully Deleted!";
			}
			else
			{
				cout << "\nItem Not Found In Inventory!";
			}
			cout << "\n===== Updated List =====\n";
			tree.showListOrder();

			break;
		}
		// Purchase Items
		case 'H':
		case 'h':
		{
			purchasingItems(items, count);
			break;
		}
		// Shows Inheritance
		case 'I':
		case 'i':
		{
			Item test;

			test.setItemName("Placeholder");
			test.setID(100);
			test.setPrice(99.99);
			test.setItemDescription("Make sure that child class works");

			test.display();

			break;
		}
		// Handle invalid menu choices
		default:
			cout << "\nInput Is Invalid!";
		}
		// Ask if user wants to return to menu
		cout << "\n\nEnter Another Menu Choice? (Y/N) ";
		cin >> ReUseMenu;

	} while (ReUseMenu == 'Y' || ReUseMenu == 'y');

	// Free dynamically allocated memory
	delete[] items;
	return 0;
}
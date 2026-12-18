#include "Functions.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

void clearScreen()
{
#ifdef _WIN32
	system("cls");
#else
	cout << "\033[2J\033[1;1H"; //ANSI escape code
#endif
}

int binarySearch_Name(const VendingMachine ListName[], int size, string key)
{
	int mid;// middle of the array
	int low = 0;// lowest point in the array
	int high = size - 1;// highest poitn in the array

	while (high >= low)  //while there are still numbers in the list
	{
		mid = (high + low) / 2; // find the middle point in the list
		if (ListName[mid].getItemName() < key) // if the middle value in the list is smaller than the number we are looking for
		{
			low = mid + 1; // make the middle point the new low
		}
		else if (ListName[mid].getItemName() > key) // if the middle value in the list is greater than the number we're looking for
		{
			high = mid - 1; // make the middle point the new high
		}
		else // do this when the middle value is the number we're looking for
		{
			return mid; // return the position of the middle value in the array
		}
	} // end of while loop

	return -1; // Value not found, return -1
}
int binarySearch_Price(const VendingMachine ListPrice[], int size, float key)
{
	int mid;
	int low;
	int high;

	low = 0;
	high = size - 1;

	while (high >= low)
	{
		mid = (high + low) / 2;
		if (ListPrice[mid].getPrice() < key)
		{
			low = mid + 1;
		}
		else if (ListPrice[mid].getPrice() > key)
		{
			high = mid - 1;
		}
		else
		{
			return mid;
		}
	}

	return -1;
}
//insertion sort function
void insertionSort(VendingMachine numbers[], int numbersSize)
{
	int i;
	int j;
	VendingMachine temp;      // Temporary variable for swap

	for (i = 1; i < numbersSize; ++i)
	{
		j = i;
		// Insert numbers[i] into sorted part
		// stopping once numbers[i] in correct position
		while (j > 0 && numbers[j].getItemName() < numbers[j - 1].getItemName())
		{

			// Swap numbers[j] and numbers[j - 1]
			temp = numbers[j];
			numbers[j] = numbers[j - 1];
			numbers[j - 1] = temp;
			--j;
		} // end of while
	} // end of for
}
void insertionSort_Price(VendingMachine arr[], int size)
{
	for (int i = 1; i < size; i++)
	{
		VendingMachine temp = arr[i];
		int j = i - 1;

		while (j >= 0 && arr[j].getPrice() > temp.getPrice())
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = temp;
	}
}
void displayInfo(const VendingMachine& item)
{
	cout << "\nName: " << item.getItemName();
	cout << "\nID: " << item.getID();
	cout << "\nPrice: " << fixed << setprecision(2) << item.getPrice();
	cout << "\nDescription: " << item.getItemDescription();
}

int findItemID(VendingMachine items[], int count, int id)
{
	for (int i = 0; i < count; i++)
	{
		if (items[i].getID() == id)
			return i;
	}
	return -1;
}

void purchasingItems(VendingMachine items[], int count)
{
	int id;
	char choice;
	float total = 0.00;

	int purchased[100];
	int purchasedItems = 0;

	cout << "\n===== Vending Machine Menu =====\n";

	for (int i = 0; i < count; i++)
	{
		cout << "\nName: " << items[i].getItemName()
			<< "\nID: " << items[i].getID()
			<< "\nPrice: " << fixed << setprecision(2) << items[i].getPrice();
	}

	do
	{
		cout << "\n\nEnter ID of Item To Purchase: ";
		cin >> id;

		int index = findItemID(items, count, id);

		if (index != -1)
		{
			total += items[index].getPrice();

			purchased[purchasedItems] = index;
			purchasedItems++;

			cout << "\nAdded: " << items[index].getItemName();
			cout << "\nCurrent Total: $" << fixed << setprecision(2) << total;
		}
		else
		{
			cout << "\nItem not found.";
		}

		cout << "\n\nPurchase another item? (Y/N): ";
		cin >> choice;
	} while (choice == 'Y' || choice == 'y');

	// Displaying Final Items Purchased

	cout << "\n\n========= Receipt ==========";

	for (int i = 0; i < purchasedItems; i++)
	{
		cout << "\n"
			<< items[purchased[i]].getItemName()
			<< " - $"
			<< fixed << setprecision(2)
			<< items[purchased[i]].getPrice()
			<< endl;
	}
	cout << "\n============================";
	cout << "\nFinal Total: $" << fixed << setprecision(2) << total;
	cout << "\n\nThank you for your purchase!";
}

void saveToFile(VendingMachine items[], int count)
{
	ofstream outFile("GroceryItems.txt");

	if (!outFile)
	{
		cout << "Error editing file..";
		return;
	}

	for (int i = 0; i < count; i++)
	{
		outFile << items[i].getItemName() << endl;
		outFile << items[i].getID() << endl;
		outFile << items[i].getPrice() << endl;
		outFile << items[i].getItemDescription() << endl;
	}

	outFile.close();
}
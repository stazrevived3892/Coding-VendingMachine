#ifndef FUNCTIONS_H

#define FUNCTIONS_H

#include "VendingMachine.h"
#include "Item.h"

int binarySearch_Name(const VendingMachine[], int, string);
int findItemID(VendingMachine[], int, int);
int binarySearch_Price(const VendingMachine[], int, float);
void purchasingItems(VendingMachine[], int);
void saveToFile(VendingMachine[], int);
void insertionSort(VendingMachine[], int);
void insertionSort_Price(VendingMachine[], int);
void displayInfo(const VendingMachine&);
void clearScreen();

#endif
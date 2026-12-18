#include "VendingMachine.h"
#include <iostream>
using namespace std;

void VendingMachine::setItemName(const string& name)
{
	itemName = name;
}

string VendingMachine::getItemName() const
{
	return itemName;
}

void VendingMachine::setID(int IDNumber)
{
	itemID = IDNumber;
}
int VendingMachine::getID() const
{
	return itemID;
}

void VendingMachine::setPrice(float price)
{
	itemPrice = price;
}

float VendingMachine::getPrice() const
{
	return itemPrice;
}

void VendingMachine::setItemDescription(const string& ItemDescription)
{
	itemDescription = ItemDescription;
}

string VendingMachine::getItemDescription() const
{
	return itemDescription;
}
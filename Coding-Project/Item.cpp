#include "Item.h"

void Item::display() const
{
	cout << "\nName: " << getItemName();
	cout << "\nID: " << getID();
	cout << "\nPrice: $" << getPrice();
	cout << "\nDescription: " << getItemDescription();
}
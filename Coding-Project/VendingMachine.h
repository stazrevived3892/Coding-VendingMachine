#ifndef VENDINGMACHINE_h

#define VENDINGMACHINE_h

#include <string>
using namespace std;

class VendingMachine
{
protected:
	string itemName;
	int itemID;
	float itemPrice;
	string itemDescription;
public:
	void setItemName(const string&);
	string getItemName() const;

	void setID(int);
	int getID() const;

	void setPrice(float);
	float getPrice() const;

	void setItemDescription(const string&);
	string getItemDescription() const;

};

#endif
#ifndef ITEM_H
#define ITEM_H

#include "VendingMachine.h"
#include <iostream>
using namespace std;

class Item : public VendingMachine
{
public:
	void display() const;
};

#endif
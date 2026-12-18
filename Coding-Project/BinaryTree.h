#ifndef BINARYTREE_H

#define BINARYTREE_H

#include "VendingMachine.h"

class BinaryTree
{
private:
	struct TreeNode
	{
		VendingMachine item;
		TreeNode* left;
		TreeNode* right;
		
		TreeNode(VendingMachine newItem, TreeNode* left1 = nullptr,
		TreeNode* right1 = nullptr)
		{
			item = newItem;
			left = left1;
			right = right1;
		}
	}; // end of struct

	TreeNode* root; // Pointer to the root of the tree
	// Helper member functions that are Private
	void insert(TreeNode*&, const VendingMachine&);
	VendingMachine* search(TreeNode*, int key) const;
	void destroySubTree(TreeNode*);
	void remove(TreeNode*&, int);
	void makeDeletion(TreeNode*&);
	void displayListOrder(TreeNode*) const;
	public:
	// These are public because they interface with main

	// Constructor
	BinaryTree() { root = nullptr; }
	~BinaryTree() { destroySubTree(root); }

	void insert(const VendingMachine& item) {insert(root, item);}
	VendingMachine* search(int key) { return search(root, key); }
	void remove(int num) { remove(root, num); }
	void showListOrder() const { displayListOrder(root); }
};

#endif // !BINARYTREE_H
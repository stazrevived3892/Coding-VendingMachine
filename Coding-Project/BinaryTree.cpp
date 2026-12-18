#include "BinaryTree.h"
#include <iostream>
#include <iomanip>
using namespace std;

void BinaryTree::insert(TreeNode*& tree, const VendingMachine& item)
{
	if (!tree)
	{
		tree = new TreeNode(item);
		return;
	}
	if (tree->item.getID() == item.getID())
	{
		return; // matched
	}
	if (item.getID() < tree->item.getID())
	{
		insert(tree->left, item);
	}
	else
	{
		insert(tree->right, item);
	}
}

VendingMachine* BinaryTree::search(TreeNode* node, int key) const
{
	if (node == nullptr)
		return nullptr;
	if (node->item.getID() == key)
		return &node->item;
	if (key < node->item.getID())
		return search(node->left, key);
	
	return search(node->right, key);
}

void BinaryTree::destroySubTree(TreeNode* tree)
{
	if (!tree)
		return;
	destroySubTree(tree->left);
	destroySubTree(tree->right);

	delete tree;
}

void BinaryTree::remove(TreeNode*& tree, int num)
{
	if (tree == nullptr)
		return;
	if (num < tree->item.getID())
		remove(tree->left, num);
	else if (num > tree->item.getID())
		remove(tree->right, num);
	else // We found the value to delete
		makeDeletion(tree);
}

void BinaryTree::makeDeletion(TreeNode*& tree)
{
	// Hold the node that will be deleted
	TreeNode* nodeToDelete = tree;

	// This pointer locates the point where the
	// left subtree is attached
	TreeNode* attachPoint;

	if (tree->right == nullptr)
	{
		tree = tree->left; // replaces with left subtree
	}
	else if (tree->left == nullptr)
	{
		tree = tree->right; // replaces with right subtree
	}
	else // Node has two children
	{
		attachPoint = tree->right;

		// Locate Smallest Node In Subtree
		// By Going Far Left As Possible
		while (attachPoint->left != nullptr)
		{
			attachPoint = attachPoint->left;
		}
		// attach the left subtree of the original one
		attachPoint->left = tree->left;

		// replace the original tree with the right subtree
		tree = tree->right;
	}

	// We've checked everything, now delete.
	delete nodeToDelete;
}

void BinaryTree::displayListOrder(TreeNode* tree) const
{
	if (tree)
	{
		displayListOrder(tree->left);

		cout << "\nName: " << tree->item.getItemName()
			 << "\nID: " << tree->item.getID()
			 << "\nPrice: " << fixed << setprecision(2) << tree->item.getPrice()
			 << "\nDescription: " << tree->item.getItemDescription();

		displayListOrder(tree->right);
	}
}
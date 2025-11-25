#ifndef _STACK_H_
#define _STACK_H_

#include <iostream>
#include <vector>
#include "genealogytree.h"

class Stack
{
private:
	std::vector<TreeNode*> elements;
public:
	void push(TreeNode* data)
	{
		elements.push_back(data);
	}

	TreeNode* pop()
	{
		if (isEmpty())
		{
			std::cout << "Stack is empty" << std::endl;
			return nullptr;
		}

		TreeNode* top = elements.back();
		elements.pop_back();
		return top;
	}

	TreeNode* peek() const
	{
		if (isEmpty())
		{
			std::cout << "Stack is empty" << std::endl;
			return nullptr;
		}
		return elements.back();
	}

	bool isEmpty() const
	{
		return elements.empty();
	}

	size_t size() const
	{
		return elements.size();
	}

	void print() const
	{
		for (auto element : elements)
		{
			std::cout << element << " ";
		}
		std::cout << std::endl;
	}
};

#endif // !STACK_H


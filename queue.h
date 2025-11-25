#ifndef _QUEUE_H_
#define _QUEUE_H_

#include <iostream>
#include <vector>
#include "genealogytree.h"

class Queue
{
private:
	std::vector<TreeNode*> elements;
public:
	void enqueue(TreeNode* data)
	{
		elements.push_back(data);
	}

	TreeNode* dequeue()
	{
		if (isEmpty())
		{
			std::cout << "Queue is empty" << std::endl;
			return nullptr;
		}

		TreeNode* frontElement = elements.front();
		elements.erase(elements.begin());
		return frontElement;
	}

	TreeNode* peek() const
	{
		if (isEmpty())
		{
			std::cout << "Queue is empty" << std::endl;
			return nullptr;
		}

		return elements.front();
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
#endif // _QUEUE_H_

// main.cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <list>
#include "GenealogyTree.h"
#include "stack.h"
#include "queue.h"

void buildTreeFromFile(const std::string& filename, GenealogyTree& tree);
std::vector< std::vector<TreeNode*> > levelOrderTraversal(TreeNode* root);
bool isDescendant(TreeNode* ancestor, TreeNode* descendant);

int main() {

    GenealogyTree tree;
    buildTreeFromFile("genealogy.txt", tree);

    std::cout << std::endl;
    std::cout << "Printing tree:" << std::endl;
    tree.printTree();
    std::cout << std::endl;
  


    std::vector<std::vector<TreeNode*>> levels = levelOrderTraversal(tree.getRoot());
    for (int i = 0; i < levels.size(); i++) {
        std::cout << "Level " << i << ": ";
        std::cout << levels[i][0]->name;
        for (int j = 1; j < levels[i].size(); j++) {
            std::cout << ", " << levels[i][j]->name;
        }

        std::cout << std::endl;
    }
	std::cout << std::endl;

    TreeNode* ancestor = tree.findNode(tree.getRoot(), "Margaret Johnson");
    TreeNode* descendant1 = tree.findNode(tree.getRoot(), "Charlotte Lee");
    TreeNode* descendant2 = tree.findNode(tree.getRoot(), "Aria Carter");
    std::cout << std::boolalpha;
    std::cout << "Is " << descendant1->name << " a descendant of " << ancestor->name << "? "
        << isDescendant(ancestor, descendant1) << std::endl;
    std::cout << "Is " << descendant2->name << " a descendant of " << ancestor->name << "? "
        << isDescendant(ancestor, descendant2) << std::endl;
   
   
    return 0;
}

void buildTreeFromFile(const std::string& filename, GenealogyTree& tree) {
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return;
    }

    while (getline(file, line)) {
        std::istringstream iss(line);
        std::string name, motherName;
        int birthYear;

        getline(iss, name, ',');
        iss.get(); // Skip the space after the comma
        getline(iss, motherName, ',');
        iss.get(); // Skip the space after the comma
        iss >> birthYear;

        tree.addChild(name, motherName, birthYear);
    }
}

std::vector<std::vector<TreeNode*>> levelOrderTraversal(TreeNode* root) {

	std::vector<std::vector<TreeNode*>> result;

    if (root == nullptr) {
        return result;
	}

    Queue queue;
	queue.enqueue(root);
    while (!queue.isEmpty())
    {
		std::vector<TreeNode*> levelNodes;
		Queue nextQueue;
        while (!queue.isEmpty())
        {
			TreeNode* node = queue.dequeue();
			levelNodes.push_back(node);
            for (TreeNode* child : node->children)
            {
				nextQueue.enqueue(child);
            }
        }
		queue = nextQueue;
		result.push_back(levelNodes);
    }
    
   
    return result;
}

bool isDescendant(TreeNode* ancestor, TreeNode* descendant) {

    if (ancestor == nullptr || descendant == nullptr) {
        return false;
	}

	Stack stack;
	stack.push(ancestor);
    while (!stack.isEmpty())
    {
        TreeNode* parent = stack.pop();
        for (TreeNode* child : parent->children)
        {
            if (child->name == descendant->name)
                return true;
            else
				stack.push(child);
        }
    }

    return false;
}

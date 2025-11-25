// GenealogyTree.cpp
#include <iostream>
#include "GenealogyTree.h"

GenealogyTree::GenealogyTree() : root(nullptr) {}

GenealogyTree::GenealogyTree(const std::string& rootName, int rootBirthYear) {
    addChild(rootName, "None", rootBirthYear);
}

void GenealogyTree::addChild(const std::string& childName, const std::string& parentName, int birthYear) {
    TreeNode* childNode = new TreeNode(childName, birthYear);

    nodeMap[childName] = childNode;
    if (parentName == "None") {
        root = childNode;
    }
    else {
        TreeNode* parentNode = nodeMap[parentName];
        parentNode->children.push_back(childNode);
    }
}

TreeNode* GenealogyTree::getRoot() const {
    return this->root;
}

TreeNode* GenealogyTree::findNode(TreeNode* start, const std::string& name) {
    if (start == nullptr) return nullptr;
    if (start->name == name) return start;

    for (auto child : start->children) {
        TreeNode* found = findNode(child, name);
        if (found) return found;
    }
    return nullptr;
}

std::vector<TreeNode*> GenealogyTree::getChildren(TreeNode* parent) {
    std::vector<TreeNode*> children;
    if (parent != nullptr) {
        for (auto child : parent->children) {
            children.push_back(child);
        }
    }
    return children;
}

std::vector<TreeNode*> GenealogyTree::getChildren(std::string motherName)
{
    std::vector<TreeNode*> children;
    TreeNode* mother = nodeMap[motherName];
    if (mother != nullptr) {
        for (auto child : mother->children) {
            children.push_back(child);
        }
    }
    return children;
}

void GenealogyTree::printTree() {
    printSubTree(root);
}


void GenealogyTree::printSubtree2(TreeNode* node, int level) {
    if (node == nullptr) return;

    // Indentation for the current level
    std::string indent(level * 2, ' '); // 2 spaces per level of depth
    std::cout << indent << "- " << node->name << " (" << node->birthYear << ")" << std::endl;

    // Recursively print each child
    for (TreeNode* child : node->children) {
        printSubtree2(child, level + 1);
    }
}

void GenealogyTree::printSubTree(TreeNode* node, const std::string& prefix, bool isLast) {
    if (node == nullptr) return;

    std::cout << prefix;

    // Check if it's the root node, which doesn't have a prefix
    if (!prefix.empty()) {
        //std::cout << (isLast ? "└── " : "├── ");
        std::cout << (isLast ? "|__ " : "|-- ");
    }

    // Print the current node
    std::cout << node->name << " (" << node->birthYear << ")" << std::endl;

    // Construct the next prefix
    std::string childPrefix = prefix + (isLast ? "    " : "|   ");

    // Print children
    for (size_t i = 0; i < node->children.size(); ++i) {
        printSubTree(node->children[i], childPrefix, i == node->children.size() - 1);
    }
}


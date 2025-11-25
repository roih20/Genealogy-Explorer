// GenealogyTree.h
#ifndef _GENEALOGYTREE_H_
#define _GENEALOGYTREE_H_

#include <string>
#include <vector>
#include <unordered_map>

struct TreeNode {
    std::string name;
    int birthYear;
    std::vector<TreeNode*> children;

    TreeNode(const std::string& name, int birthYear) : name(name), birthYear(birthYear) {}
};

class GenealogyTree {
public:
    TreeNode* root;
    std::unordered_map<std::string, TreeNode*> nodeMap;

    GenealogyTree(const std::string& rootName, int rootBirthYear);
    GenealogyTree();

    void addChild(const std::string& childName, const std::string& parentName, int birthYear);
    TreeNode* getRoot() const;
    TreeNode* findNode(TreeNode* start, const std::string& name);

    std::vector<TreeNode*> getChildren(TreeNode* parent);
    std::vector<TreeNode*> getChildren(std::string motherName);

    void printTree();

private:
    void printSubtree2(TreeNode* node, int level);
    void printSubTree(TreeNode* node, const std::string& prefix = "", bool isLast = true);
};

#endif // _GENEALOGYTREE_H_

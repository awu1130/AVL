#pragma once
#include <iostream>
#include <sstream>
#include <utility>
#include <vector>
#include <cctype>

struct Student {
    std::string name;
    std::string ufid;
    Student(std::string  x, std::string  y) : name(std::move(x)), ufid(std::move(y)) {}
};

struct TreeNode {
    Student student;
    int height = 1;
    TreeNode *left;
    TreeNode *right;
    TreeNode(Student &x) : student(x), left(nullptr), right(nullptr) {}
};

class AVLTree {
    int findHeight(TreeNode* node);
    TreeNode* rotateRight(TreeNode* node);
    TreeNode* rotateLeft(TreeNode* node);
    // the following functions' pseudocode and logic, including any helper functions, were based entirely on the "Trees" and "Balanced Trees" powerpoints
    // the pseudocode is copied in my comments
    TreeNode* InsertHelper(TreeNode* node, const std::string& name, const std::string& ufid);
    TreeNode* RemoveHelper(TreeNode* node, const std::string& ufid);
    TreeNode* SearchIDHelper(TreeNode* node, const std::string& ufid, std::vector<std::string>& store);
    TreeNode* SearchNameHelper(TreeNode* node, const std::string& name, std::vector<std::string>& store);
    TreeNode* PrintInOrderHelper(TreeNode* node, std::vector<std::string>& store);
    TreeNode* PrintPreOrderHelper(TreeNode* node, std::vector<std::string>& store);
    TreeNode* PrintPostOrderHelper(TreeNode* node, std::vector<std::string>& store);
    TreeNode* RemoveInOrderHelper(TreeNode* node, int& n, std::string& desiredID);
    TreeNode* TestHelper(TreeNode* node, std::vector<std::string>& store);
public:
    TreeNode* root;
    void insert(const std::string& name, const std::string& ufid) {
        this->root = InsertHelper(this->root, name, ufid);
    }
    void printInOrder() {
        std::vector<std::string> store;
        PrintInOrderHelper(root, store);
        for (unsigned int i = 0; i < store.size(); i++) {
            if (i != store.size() - 1) {
                std::cout << store[i] << ", ";
            }
            else {
                std::cout << store[i] << "\n";
            }
        }
        store.clear();
    }
    void printPreOrder() {
        std::vector<std::string> store;
        PrintPreOrderHelper(root, store);
        for (unsigned int i = 0; i < store.size(); i++) {
            if (i != store.size() - 1) {
                std::cout << store[i] << ", ";
            }
            else {
                std::cout << store[i] << "\n";
            }
        }
        store.clear();
    }
    void printPostOrder() {
        std::vector<std::string> store;
        PrintPostOrderHelper(root, store);
        for (unsigned int i = 0; i < store.size(); i++) {
            if (i != store.size() - 1) {
                std::cout << store[i] << ", ";
            }
            else {
                std::cout << store[i] << "\n";
            }
        }
        store.clear();
    }
    void remove(const std::string& ufid) {
        this->root = RemoveHelper(this->root, ufid);
    }
    void searchID(const std::string& ufid) {
        std::vector<std::string> store;
        SearchIDHelper(this->root, ufid, store);
        if (store.empty()) {
            std::cout << "unsuccessful\n";
        }
        else {
            store.clear();
        }
    }
    void searchName(const std::string& name) {
        std::vector<std::string> store;
        SearchNameHelper(this->root, name, store);
        if (!store.empty()) {
            for (unsigned int i = 0; i < store.size(); i++) {
                std::cout << store[i] << "\n";
            }
        }
        else {
            std::cout << "unsuccessful\n";
        }
        store.clear();
    }
    void printLevelCount() {
        if (this->root == nullptr) {
            std::cout << "0" << "\n";
        }
        else {
            this->root->height = 1 + std::max(findHeight(this->root->left), findHeight(this->root->right));
            std::cout << this->root->height << "\n";
        }
    }
    void removeInOrder(int n) {
        std::string desiredID = "";
        RemoveInOrderHelper(this->root, n, desiredID);
        if (!desiredID.empty()) {
            this->root = RemoveHelper(this->root, desiredID);
        }
        else {
            std::cout<<"unsuccessful\n";
        }
    }
    // for catch2 testing
    std::vector<std::string> test() {
        std::vector<std::string> store;
        TestHelper(this->root, store);
        std::vector<std::string> returnVec = store;
        store.clear();
        return returnVec;
    }
    std::vector<std::string> searchTest(const std::string& name) {
        std::vector<std::string> store;
        SearchNameHelper(this->root, name, store);
        std::vector<std::string> returnVec = store;
        store.clear();
        return returnVec;
    }
    static bool checkName(std::string name) {
        for (char c: name) {
            if (isalpha(c) == false && c != ' ') {
                return false;
            }
        }
        return true;
    }
    static bool checkID(std::string ID) {
        for (char c: ID) {
            if (isdigit(c) == false) {
                return false;
            }
        }
        return true;
    }
    AVLTree() : root() {}
    // Destructor
    ~AVLTree() {
        delete root;
    }
};


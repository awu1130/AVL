#include "AVLh.h"

int AVLTree::findHeight(TreeNode *node) {
    if (node == nullptr) {
        return 0;
    }
    else {
        return node->height;
    }
}

TreeNode *AVLTree::rotateLeft(TreeNode* node) {
    TreeNode* grandchild = node->right->left;
    TreeNode* newParent = node->right;
    newParent->left = node;
    node->right = grandchild;
    node->height = 1 + std::max(findHeight(node->left), findHeight(node->right));
    newParent->height = 1 + std::max(findHeight(newParent->left), findHeight(newParent->right));
    return newParent;
}

TreeNode *AVLTree::rotateRight(TreeNode* node) {
    TreeNode* grandchild = node->left->right;
    TreeNode* newParent = node->left;
    newParent->right = node;
    node->left = grandchild;
    node->height = 1 + std::max(findHeight(node->left), findHeight(node->right));
    newParent->height = 1 + std::max(findHeight(newParent->left), findHeight(newParent->right));
    return newParent;
}

TreeNode *AVLTree::InsertHelper(TreeNode *node, const std::string& name, const std::string& ufid) {
    // initialize student object to be added to node
    Student student(name, ufid);

    if (node == nullptr) {
        std::cout<<"successful\n";
        return new TreeNode(student);
    }
    else if (ufid == node->student.ufid) {
        std::cout<<"unsuccessful\n";
        return node;
    }
    else if (ufid < node->student.ufid) {
        node->left = InsertHelper(node->left, name, ufid);
    }
    else {
        node->right = InsertHelper(node->right, name, ufid);
    }
    // update height
    node->height = 1 + std::max(findHeight(node->left), findHeight(node->right));
    // rotations
    // if tree is right heavy
    if (findHeight(node->left) - findHeight(node->right) > 1 && ufid < node->left->student.ufid)
        return rotateRight(node);
    // if tree is left heavy
    if (findHeight(node->left) - findHeight(node->right) < -1 && ufid > node->right->student.ufid)
        return rotateLeft(node);
    // if tree is left right
    if (findHeight(node->left) - findHeight(node->right) > 1 && ufid > node->left->student.ufid)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // if tree is right left
    if (findHeight(node->left) - findHeight(node->right) < -1 && ufid < node->right->student.ufid)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

// delete for memory
TreeNode *AVLTree::RemoveHelper(TreeNode* node, const std::string& ufid) {
    if (node == nullptr) {
        std::cout<<"unsuccessful\n";
        return nullptr;
    }
        // create return node so that the original's memory can be deleted?
        // compare the item to the data at the local root
        // if the item is less than the data at the local root
    else if (ufid < node->student.ufid) {
        // return the result of deleting from the left subtree
        node->left = RemoveHelper(node->left, ufid);
    }
        // else if the item is greater than the local root
    else if (ufid > node->student.ufid) {
        // return the result of deleting from the right subtree
        node->right = RemoveHelper(node->right, ufid);
    }
        // the item is in the local root
    else {
        // if the local root has no children
        if (node->left == nullptr && node->right == nullptr) {
            // set the parent of the local root to reference null
            node = nullptr;
            std::cout<<"successful\n";
        }
            // if the local root has one child
        else if (node->left != nullptr && node->right == nullptr){
            //set the parent of the local root to reference that child
            node = node->left;
            std::cout<<"successful\n";
        }
        else if (node->left == nullptr && node->right != nullptr){
            //set the parent of the local root to reference that child
            node = node->right;
            std::cout<<"successful\n";
        }
            // must prioritize replacing a removed node with its inorder successor for the case where the deleted node has two children
            // else find the inorder successor
        else {
            TreeNode* temp = node->right;
            // find the leftmost node in the right subtree of the left child
            while (temp->left != nullptr) {
                temp = temp->left;
            }
            // copy its data into the local root's data and delete inorder successor
            node->student.name = temp->student.name;
            node->student.ufid = temp->student.ufid;
            node->height = temp->height;
            node->right = RemoveHelper(node->right, temp->student.ufid);
        }
    }
    return node;
}

TreeNode *AVLTree::SearchIDHelper(TreeNode* node, const std::string& ufid, std::vector<std::string>& store) {
    // if the tree is empty
    if (node == nullptr) {
        std::cout << "";
    }
        // val is integer ufid
        // else if the target matches the root node's data
    else if (ufid == node->student.ufid) {
        // return the data stored at the root node
        std::cout << node->student.name << "\n";
        store.push_back(node->student.name);
    }
        // else if the target is less than the root node's data
    else if (ufid < node->student.ufid) {
        // return the result of searching the left subtree of the root
        SearchIDHelper(node->left, ufid, store);
    }
    else {
        // return the result of searching the right subtree of the root
        SearchIDHelper(node->right, ufid, store);
    }
    return node;
}

TreeNode *AVLTree::SearchNameHelper(TreeNode* node, const std::string& name, std::vector<std::string>& store) {
    if (node == nullptr) {
        std::cout << "";
    }
    else {
        // visit root
        if (name == node->student.name) {
            store.push_back(node->student.ufid);
        }
        // visit left subtree
        SearchNameHelper(node->left, name, store);
        // visit right subtree
        SearchNameHelper(node->right, name, store);
    }
    return node;
}

TreeNode *AVLTree::PrintInOrderHelper(TreeNode* node, std::vector<std::string>& store) {
    if (node == nullptr) {
        std::cout << "";
    }
    else {
        // visit the left subtree
        PrintInOrderHelper(node->left, store);
        // visit the root
        // std::cout << node->student.name << ", ";
        store.push_back(node->student.name);
        // visit the right subtree
        PrintInOrderHelper(node->right, store);
    }
    return node;
}

TreeNode *AVLTree::PrintPreOrderHelper(TreeNode* node, std::vector<std::string>& store) {
    if (node == nullptr) {
        std::cout << "";
    }
    else {
        // visit root
        //std::cout << node->student.name << ", ";
        store.push_back(node->student.name);
        // visit left subtree
        PrintPreOrderHelper(node->left, store);
        // visit right subtree
        PrintPreOrderHelper(node->right, store);
    }
    return node;
}

TreeNode *AVLTree::PrintPostOrderHelper(TreeNode* node, std::vector<std::string>& store) {
    if (node == nullptr) {
        std::cout << "";
    }
    else {
        // visit left subtree
        PrintPostOrderHelper(node->left, store);
        // visit right subtree
        PrintPostOrderHelper(node->right, store);
        // visit root
        //std::cout << node->student.name << ", ";
        store.push_back(node->student.name);
    }
    return node;
}

TreeNode* AVLTree::RemoveInOrderHelper(TreeNode *node, int& n, std::string& desiredID) {
    if (node == nullptr) {
        std::cout << "";
    } else {
        // visit the left subtree
        RemoveInOrderHelper(node->left, n, desiredID);
        // visit the root
        n--;
        if (n == -1) {
            desiredID = node->student.ufid;
        }
        // visit the right subtree
        RemoveInOrderHelper(node->right, n, desiredID);
    }
    return node;
}

TreeNode* AVLTree::TestHelper(TreeNode *node, std::vector<std::string>& store) {
    if (node == nullptr) {
        std::cout << "";
    }
    else {
        // visit the left subtree
        TestHelper(node->left, store);
        // visit the root
        store.push_back(node->student.ufid);
        // visit the right subtree
        TestHelper(node->right, store);
    }
    return node;
}
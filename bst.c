#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

// Create a new BST node
BSTNode* createBSTNode(const char* place, int priority, const char* desc) {
    BSTNode* newNode = (BSTNode*)malloc(sizeof(BSTNode));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    strcpy(newNode->placeName, place);
    newNode->priority = priority;
    strcpy(newNode->description, desc);
    newNode->left = NULL;
    newNode->right = NULL;
    
    return newNode;
}

// Insert node into BST (based on priority)
BSTNode* insertBST(BSTNode* root, BSTNode* newNode) {
    if (root == NULL) {
        return newNode;
    }
    
    if (newNode->priority < root->priority) {
        root->left = insertBST(root->left, newNode);
    } else if (newNode->priority > root->priority) {
        root->right = insertBST(root->right, newNode);
    } else {
        printf("Priority %d already exists. Node not inserted.\n", newNode->priority);
        free(newNode);
    }
    
    return root;
}

// Search for a node by priority
BSTNode* searchBST(BSTNode* root, int priority) {
    if (root == NULL || root->priority == priority) {
        return root;
    }
    
    if (priority < root->priority) {
        return searchBST(root->left, priority);
    } else {
        return searchBST(root->right, priority);
    }
}

// Inorder traversal (displays places in priority order)
void inorderTraversal(BSTNode* root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printf("Priority %d: %s - %s\n", root->priority, 
               root->placeName, root->description);
        inorderTraversal(root->right);
    }
}

// Count nodes in BST
int countBSTNodes(BSTNode* root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countBSTNodes(root->left) + countBSTNodes(root->right);
}

// Free BST
void freeBST(BSTNode* root) {
    if (root != NULL) {
        freeBST(root->left);
        freeBST(root->right);
        free(root);
    }
}

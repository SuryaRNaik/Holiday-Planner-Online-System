#ifndef BST_H
#define BST_H

// BST Node for Itinerary (places to visit)
typedef struct BSTNode {
    char placeName[100];
    int priority;              // Priority/order of visit
    char description[200];
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

// Function prototypes
BSTNode* createBSTNode(const char* place, int priority, const char* desc);
BSTNode* insertBST(BSTNode* root, BSTNode* newNode);
BSTNode* searchBST(BSTNode* root, int priority);
void inorderTraversal(BSTNode* root);
void freeBST(BSTNode* root);
int countBSTNodes(BSTNode* root);

#endif

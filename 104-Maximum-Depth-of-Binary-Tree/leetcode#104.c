
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/*
 * LeetCode 104
 * Maximum Depth of Binary Tree
 *
 * TODO: Implement your solution here.
 */
#define capacity 10000
int maxDepth(struct TreeNode* root) {
    int depth=0;
    int currentLevelCount=0;
    int nextLevelCount=0;
    
    int front=0;
    int rear=0;
    int size=0;
    struct TreeNode *queue[capacity];
    if(root==NULL)
        return 0;
    queue[0]=root;

    currentLevelCount=0;
    nextLevelCount++;
    rear++;
    size++;
    while(size!=0)
    {
        currentLevelCount=nextLevelCount;
        nextLevelCount=0;
        while(currentLevelCount!=0)
        {
            if(queue[front]->left!=NULL)
            {
                queue[rear]=queue[front]->left;
                rear++;
                size++;
                nextLevelCount++;
            }
            if(queue[front]->right!=NULL)
            {
                queue[rear]=queue[front]->right;
                rear++;
                size++;
                nextLevelCount++;
            }
            front++;
            size--;
            currentLevelCount--;
            if(currentLevelCount==0)
                depth++;
        }
        
    }    
    return depth;


    //     if (root == NULL)
    //     return 0;

    // int leftDepth = maxDepth(root->left);
    // int rightDepth = maxDepth(root->right);
    
    // if (leftDepth > rightDepth)
    //     return leftDepth + 1;
    // else
    //     return rightDepth + 1;

}

/* ---------- Test utilities ---------- */

struct TreeNode* newNode(int val) {
    struct TreeNode* node = malloc(sizeof(*node));

    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    node->val = val;
    node->left = NULL;
    node->right = NULL;

    return node;
}

void freeTree(struct TreeNode* root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

void runTest(
    int testNumber,
    const char* description,
    struct TreeNode* root,
    int expected
) {
    int actual = maxDepth(root);

    printf(
        "[%s] Test %02d | %-28s | Expected: %d, Actual: %d\n",
        actual == expected ? "PASS" : "FAIL",
        testNumber,
        description,
        expected,
        actual
    );

    freeTree(root);
}

/* ---------- Test cases ---------- */

int main(void) {
    struct TreeNode *root;

    // Test 01: Empty tree
    runTest(1, "Empty tree", NULL, 0);

    // Test 02: Single node
    root = newNode(1);
    runTest(2, "Single node", root, 1);

    // Test 03: Two nodes, left
    root = newNode(1);
    root->left = newNode(2);
    runTest(3, "Two nodes - left", root, 2);

    // Test 04: Two nodes, right
    root = newNode(1);
    root->right = newNode(2);
    runTest(4, "Two nodes - right", root, 2);

    // Test 05: Complete tree, depth 3
    root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);
    root->right->left = newNode(6);
    root->right->right = newNode(7);
    runTest(5, "Complete tree - depth 3", root, 3);

    // Test 06: LeetCode example
    //       3
    //      / \
    //     9  20
    //       /  \
    //      15   7
    root = newNode(3);
    root->left = newNode(9);
    root->right = newNode(20);
    root->right->left = newNode(15);
    root->right->right = newNode(7);
    runTest(6, "LeetCode example", root, 3);

    // Test 07: Left-skewed tree, depth 5
    root = newNode(1);
    root->left = newNode(2);
    root->left->left = newNode(3);
    root->left->left->left = newNode(4);
    root->left->left->left->left = newNode(5);
    runTest(7, "Left-skewed tree", root, 5);

    // Test 08: Right-skewed tree, depth 5
    root = newNode(1);
    root->right = newNode(2);
    root->right->right = newNode(3);
    root->right->right->right = newNode(4);
    root->right->right->right->right = newNode(5);
    runTest(8, "Right-skewed tree", root, 5);

    // Test 09: Uneven branches
    //         1
    //        / \
    //       2   3
    //      /     \
    //     4       5
    //    /
    //   6
    root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->left->left = newNode(6);
    root->right->right = newNode(5);
    runTest(9, "Uneven branches", root, 4);

    // Test 10: Mixed structure
    //           1
    //          / \
    //         2   3
    //          \   \
    //           4   5
    //          /     \
    //         6       7
    //        /
    //       8
    root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->right = newNode(4);
    root->left->right->left = newNode(6);
    root->left->right->left->left = newNode(8);
    root->right->right = newNode(5);
    root->right->right->right = newNode(7);
    runTest(10, "Mixed structure", root, 5);

    return 0;
}

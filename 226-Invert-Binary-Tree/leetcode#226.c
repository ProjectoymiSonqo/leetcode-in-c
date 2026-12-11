
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct TreeNode
{
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

// ========================================
// Your solution
// ========================================

struct TreeNode* invertTree(struct TreeNode* root)
{
    // Write your code here
    if(root==NULL)
        return NULL;
    invertTree(root->left);
    invertTree(root->right);
    struct TreeNode *temp=root->left;
    root->left=root->right;
    root->right=temp;
    
    return root;
}

// ========================================
// Test utilities
// ========================================

struct TreeNode* createNode(int val)
{
    struct TreeNode* node = malloc(sizeof(struct TreeNode));

    if(node == NULL)
        exit(EXIT_FAILURE);

    node->val = val;
    node->left = NULL;
    node->right = NULL;

    return node;
}

void freeTree(struct TreeNode* root)
{
    if(root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);

    free(root);
}

// Print tree structure using preorder traversal.
// NULL markers are included to preserve structure.

void printTree(struct TreeNode* root)
{
    if(root == NULL)
    {
        printf("NULL ");
        return;
    }

    printf("%d ", root->val);

    printTree(root->left);
    printTree(root->right);
}

// Compare actual and expected trees.

bool compareTree(struct TreeNode* p, struct TreeNode* q)
{
    if(p == NULL || q == NULL)
        return p == q;

    if(p->val != q->val)
        return false;

    return compareTree(p->left, q->left) &&
           compareTree(p->right, q->right);
}

int passed = 0;
int total = 0;

void runTest(int id,
             const char* description,
             struct TreeNode* root,
             struct TreeNode* expected)
{
    total++;

    printf("\n========================================\n");
    printf("Test %d: %s\n", id, description);

    printf("Input:    ");
    printTree(root);
    printf("\n");

    struct TreeNode* result = invertTree(root);

    printf("Output:   ");
    printTree(result);
    printf("\n");

    printf("Expected: ");
    printTree(expected);
    printf("\n");

    if(compareTree(result, expected))
    {
        printf("Result: PASS\n");
        passed++;
    }
    else
    {
        printf("Result: FAIL\n");
    }

    freeTree(result);
    freeTree(expected);
}

// ========================================
// Main test cases
// ========================================

int main(void)
{
    struct TreeNode *root;
    struct TreeNode *expected;

    // Test 1: Empty tree

    runTest(1, "Empty tree", NULL, NULL);


    // Test 2: Single node

    root = createNode(1);
    expected = createNode(1);

    runTest(2, "Single node", root, expected);


    // Test 3: Three nodes
    //
    //      2             2
    //     / \           / \
    //    1   3   -->   3   1

    root = createNode(2);
    root->left = createNode(1);
    root->right = createNode(3);

    expected = createNode(2);
    expected->left = createNode(3);
    expected->right = createNode(1);

    runTest(3, "Three nodes", root, expected);


    // Test 4: Complete binary tree
    //
    //        4                 4
    //      /   \             /   \
    //     2     7           7     2
    //    / \   / \   -->   / \   / \
    //   1   3 6   9       9   6 3   1

    root = createNode(4);
    root->left = createNode(2);
    root->right = createNode(7);
    root->left->left = createNode(1);
    root->left->right = createNode(3);
    root->right->left = createNode(6);
    root->right->right = createNode(9);

    expected = createNode(4);
    expected->left = createNode(7);
    expected->right = createNode(2);
    expected->left->left = createNode(9);
    expected->left->right = createNode(6);
    expected->right->left = createNode(3);
    expected->right->right = createNode(1);

    runTest(4, "Complete binary tree", root, expected);


    // Test 5: Left-skewed tree
    //
    //       1          1
    //      /            \
    //     2      -->     2
    //    /                \
    //   3                  3

    root = createNode(1);
    root->left = createNode(2);
    root->left->left = createNode(3);

    expected = createNode(1);
    expected->right = createNode(2);
    expected->right->right = createNode(3);

    runTest(5, "Left-skewed tree", root, expected);


    // Test 6: Right-skewed tree

    root = createNode(1);
    root->right = createNode(2);
    root->right->right = createNode(3);

    expected = createNode(1);
    expected->left = createNode(2);
    expected->left->left = createNode(3);

    runTest(6, "Right-skewed tree", root, expected);


    // Test 7: Zigzag tree
    //
    //     1               1
    //    /                 \
    //   2         -->       2
    //    \                 /
    //     3               3
    //    /                 \
    //   4                   4

    root = createNode(1);
    root->left = createNode(2);
    root->left->right = createNode(3);
    root->left->right->left = createNode(4);

    expected = createNode(1);
    expected->right = createNode(2);
    expected->right->left = createNode(3);
    expected->right->left->right = createNode(4);

    runTest(7, "Zigzag tree", root, expected);


    // Test 8: Duplicate values
    //
    //      1             1
    //     / \           / \
    //    1   1   -->   1   1
    //   /                   \
    //  1                     1

    root = createNode(1);
    root->left = createNode(1);
    root->right = createNode(1);
    root->left->left = createNode(1);

    expected = createNode(1);
    expected->left = createNode(1);
    expected->right = createNode(1);
    expected->right->right = createNode(1);

    runTest(8, "Duplicate values", root, expected);


    // Test 9: Negative values

    root = createNode(0);
    root->left = createNode(-10);
    root->right = createNode(10);

    expected = createNode(0);
    expected->left = createNode(10);
    expected->right = createNode(-10);

    runTest(9, "Negative values", root, expected);


    // Test 10: Ah-Hua's notebook example
    //
    //         1                  1
    //       /   \              /   \
    //      2     3            3     2
    //     / \   / \   -->    / \   / \
    //    4   5 6   7        7   6 5   4
    //   /                              \
    //  8                                8

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->left = createNode(6);
    root->right->right = createNode(7);
    root->left->left->left = createNode(8);

    expected = createNode(1);
    expected->left = createNode(3);
    expected->right = createNode(2);
    expected->left->left = createNode(7);
    expected->left->right = createNode(6);
    expected->right->left = createNode(5);
    expected->right->right = createNode(4);
    expected->right->right->right = createNode(8);

    runTest(10, "Ah-Hua's notebook example",
            root, expected);


    // Final result

    printf("\n========================================\n");
    printf("Passed: %d / %d\n", passed, total);
    printf("========================================\n");

    return 0;
}

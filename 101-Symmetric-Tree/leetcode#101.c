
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

// Write your helper function here.

bool mirrorCheck(struct TreeNode* p, struct TreeNode* q)
{
    // 遞迴遍歷與比較邏輯
    if(p==NULL||q==NULL)
    {
        if(p==NULL&&q==NULL)
            return true;
        else
            return false;
    }
    if(p->val!=q->val)
        return false;
    bool leftresult=mirrorCheck(p->right,q->left);
    if(leftresult==false)
        return false;
    bool rightresult=mirrorCheck(p->left,q->right);
    if(rightresult==false)
        return false;
    return true;
}
bool isSymmetric(struct TreeNode* root)
{
    // Write your code here.
    if(root==NULL)
        return true;
    if(root->left==NULL||root->right==NULL)
    {
        if(root->left==NULL&&root->right==NULL)
            return true;
        else
            return false;
    }
    struct TreeNode *rootleft=root->left;
    struct TreeNode *rootright=root->right;
    return mirrorCheck(rootleft,rootright);
//    return false;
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

int passed = 0;
int total = 0;

void runTest(int id,
             const char* description,
             struct TreeNode* root,
             bool expected)
{
    total++;

    printf("\n========================================\n");
    printf("Test %d: %s\n", id, description);

    printf("Input:    ");
    printTree(root);
    printf("\n");

    bool result = isSymmetric(root);

    printf("Output:   %s\n", result ? "true" : "false");
    printf("Expected: %s\n", expected ? "true" : "false");

    if(result == expected)
    {
        printf("Result: PASS\n");
        passed++;
    }
    else
    {
        printf("Result: FAIL\n");
    }

    freeTree(root);
}

// ========================================
// Main test cases
// ========================================

int main(void)
{
    struct TreeNode *root;

    // Test 1: Empty tree
    // Extra robustness test.

    runTest(1, "Empty tree", NULL, true);


    // Test 2: Single node
    //
    //     1

    root = createNode(1);

    runTest(2, "Single node", root, true);


    // Test 3: Basic symmetric tree
    //
    //      1
    //     / \
    //    2   2

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(2);

    runTest(3, "Basic symmetric tree", root, true);


    // Test 4: Different values
    //
    //      1
    //     / \
    //    2   3

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);

    runTest(4, "Different values", root, false);


    // Test 5: Complete symmetric tree
    //
    //        1
    //      /   \
    //     2     2
    //    / \   / \
    //   3   4 4   3

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(2);
    root->left->left = createNode(3);
    root->left->right = createNode(4);
    root->right->left = createNode(4);
    root->right->right = createNode(3);

    runTest(5, "Complete symmetric tree", root, true);


    // Test 6: Same values, asymmetric structure
    //
    //        1
    //      /   \
    //     2     2
    //      \     \
    //       3     3

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(2);
    root->left->right = createNode(3);
    root->right->right = createNode(3);

    runTest(6, "Asymmetric structure", root, false);


    // Test 7: Outer symmetry
    //
    //        1
    //      /   \
    //     2     2
    //    /       \
    //   3         3

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(2);
    root->left->left = createNode(3);
    root->right->right = createNode(3);

    runTest(7, "Outer symmetry", root, true);


    // Test 8: Inner symmetry
    //
    //        1
    //      /   \
    //     2     2
    //      \   /
    //       3 3

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(2);
    root->left->right = createNode(3);
    root->right->left = createNode(3);

    runTest(8, "Inner symmetry", root, true);


    // Test 9: Missing subtree
    //
    //      1
    //     /
    //    2

    root = createNode(1);
    root->left = createNode(2);

    runTest(9, "Missing subtree", root, false);


    // Test 10: Identical but not mirrored
    //
    //        1
    //      /   \
    //     2     2
    //    / \   / \
    //   3   4 3   4

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(2);
    root->left->left = createNode(3);
    root->left->right = createNode(4);
    root->right->left = createNode(3);
    root->right->right = createNode(4);

    runTest(10, "Identical but not mirrored", root, false);


    // Test 11: Deep symmetric tree
    //
    //           1
    //         /   \
    //        2     2
    //       /       \
    //      3         3
    //       \       /
    //        4     4

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(2);
    root->left->left = createNode(3);
    root->right->right = createNode(3);
    root->left->left->right = createNode(4);
    root->right->right->left = createNode(4);

    runTest(11, "Deep symmetric tree", root, true);


    // Test 12: Deep asymmetric tree
    //
    //           1
    //         /   \
    //        2     2
    //       /       \
    //      3         3
    //       \       /
    //        4     5

    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(2);
    root->left->left = createNode(3);
    root->right->right = createNode(3);
    root->left->left->right = createNode(4);
    root->right->right->left = createNode(5);

    runTest(12, "Deep asymmetric tree", root, false);


    // Test 13: Negative values

    root = createNode(0);
    root->left = createNode(-1);
    root->right = createNode(-1);

    runTest(13, "Negative values", root, true);


    // Test 14: Duplicate values, missing node
    //
    //        1
    //      /   \
    //     1     1
    //    / \     \
    //   1   1     1

    root = createNode(1);
    root->left = createNode(1);
    root->right = createNode(1);
    root->left->left = createNode(1);
    root->left->right = createNode(1);
    root->right->right = createNode(1);

    runTest(14, "Duplicate values with missing node",
            root, false);


    // Final result

    printf("\n========================================\n");
    printf("Passed: %d / %d\n", passed, total);
    printf("========================================\n");

    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ========================================
 * Your Solution
 * ======================================== */
#define capacity 2000
int** levelOrder(struct TreeNode* root,
                 int* returnSize,
                 int** returnColumnSizes)
{
    // TODO: Implement your solution here.
    int depth=0;
    int currentLevelCount=0;
    int nextLevelCount=0;
    
    int front=0;
    int rear=0;
    int size=0;
    struct TreeNode *queue[capacity];
    *returnSize = 0;
    *returnColumnSizes = NULL;
    if(root==NULL)
        return NULL;
    queue[0]=root;
    currentLevelCount=0;
    nextLevelCount++;
    rear++;
    size++;
    int col_size[2000];
    int **mat=malloc((depth+1)*sizeof(int *));
    if(mat==NULL)
    {
        return NULL;
    }
    while(size!=0)
    {
        if(depth==0)
        {
            col_size[depth]=nextLevelCount;
            mat[depth]=malloc(col_size[depth]*sizeof(int));
            if(mat[depth]==NULL)
            {
                free(mat);
                return NULL;
            }
            mat[depth][col_size[depth]-1]=root->val;
        }
        else
        {
            col_size[depth]=nextLevelCount;
            int **tmp=realloc(mat,(depth+1)*sizeof(int *));
            if(tmp==NULL)
            {
                for(int i=0;i<depth;i++)
                {
                    free(mat[i]);
                }

                free(mat);
                return NULL;
            }
            mat=tmp;       
            mat[depth]=malloc(col_size[depth]*sizeof(int));     
            if(mat[depth]==NULL)
            {
                for(int i=0;i<depth;i++)
                {
                    free(mat[i]);
                }

                free(mat);
                return NULL;
            }

            for(int i=0;i<nextLevelCount;i++)
            {
                mat[depth][i]=queue[front+i]->val;
            }
        }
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
            {
                depth++;
                
            }            
        }
    }
    int *returnCols=malloc(depth*sizeof(int));
    if(returnCols==NULL)
    {
        for(int i=0;i<depth;i++)
        {
            free(mat[i]);
        }

        free(mat);
        return NULL;
    }

    for(int i=0;i<depth;i++)
    {
        returnCols[i]=col_size[i];
    }
    *returnSize = depth;
    *returnColumnSizes=returnCols;
    return mat;
}

/* ========================================
 * Test Environment
 * ======================================== */

struct TreeNode* newNode(int val)
{
    struct TreeNode* node = malloc(sizeof(*node));

    if (node == NULL)
        exit(EXIT_FAILURE);

    node->val = val;
    node->left = NULL;
    node->right = NULL;

    return node;
}

void freeTree(struct TreeNode* root)
{
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

void printResult(int** result,
                 int returnSize,
                 const int* columnSizes)
{
    printf("[");

    for (int i = 0; i < returnSize; i++)
    {
        printf("[");

        for (int j = 0; j < columnSizes[i]; j++)
        {
            printf("%d", result[i][j]);

            if (j < columnSizes[i] - 1)
                printf(", ");
        }

        printf("]");

        if (i < returnSize - 1)
            printf(", ");
    }

    printf("]");
}

bool compareResult(int** result,
                   int returnSize,
                   int* columnSizes,
                   int** expected,
                   int expectedSize,
                   const int* expectedColumnSizes)
{
    if (returnSize != expectedSize)
        return false;

    if (returnSize == 0)
        return true;

    if (result == NULL || columnSizes == NULL)
        return false;

    for (int i = 0; i < returnSize; i++)
    {
        if (columnSizes[i] != expectedColumnSizes[i])
            return false;

        if (result[i] == NULL)
            return false;

        for (int j = 0; j < columnSizes[i]; j++)
        {
            if (result[i][j] != expected[i][j])
                return false;
        }
    }

    return true;
}

void freeResult(int** result,
                int returnSize,
                int* columnSizes)
{
    if (result != NULL)
    {
        for (int i = 0; i < returnSize; i++)
            free(result[i]);

        free(result);
    }

    free(columnSizes);
}

int passed = 0;
int total = 0;

void runTest(const char* name,
             struct TreeNode* root,
             int** expected,
             int expectedSize,
             const int* expectedColumnSizes)
{
    int returnSize = 0;
    int* returnColumnSizes = NULL;

    int** result = levelOrder(
        root,
        &returnSize,
        &returnColumnSizes
    );

    bool success = compareResult(
        result,
        returnSize,
        returnColumnSizes,
        expected,
        expectedSize,
        expectedColumnSizes
    );

    total++;

    if (success)
        passed++;

    printf("\n[Test %02d] %s\n", total, name);

    printf("Expected : ");
    printResult(expected,
                expectedSize,
                expectedColumnSizes);

    printf("\nActual   : ");

    if (returnSize == 0)
        printf("[]");
    else if (returnSize > 0 &&
             result != NULL &&
             returnColumnSizes != NULL)
        printResult(result,
                    returnSize,
                    returnColumnSizes);
    else
        printf("Invalid result");

    printf("\nStatus   : %s\n",
           success ? "PASS" : "FAIL");

    freeResult(result,
               returnSize,
               returnColumnSizes);

    freeTree(root);
}

/* ========================================
 * Test Cases
 * ======================================== */

int main(void)
{
    struct TreeNode* root;

    /* Test 1: Empty Tree */

    runTest("Empty Tree",
            NULL, NULL, 0, NULL);


    /* Test 2: Single Node */

    root = newNode(1);

    runTest("Single Node",
            root,
            (int*[]){(int[]){1}},
            1,
            (int[]){1});


    /* Test 3: Left Child Only */

    root = newNode(1);
    root->left = newNode(2);

    runTest("Left Child Only",
            root,
            (int*[]){
                (int[]){1},
                (int[]){2}
            },
            2,
            (int[]){1, 1});


    /* Test 4: Right Child Only */

    root = newNode(1);
    root->right = newNode(2);

    runTest("Right Child Only",
            root,
            (int*[]){
                (int[]){1},
                (int[]){2}
            },
            2,
            (int[]){1, 1});


    /* Test 5: Complete Binary Tree */

    root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);

    root->left->left = newNode(4);
    root->left->right = newNode(5);
    root->right->left = newNode(6);
    root->right->right = newNode(7);

    runTest("Complete Binary Tree",
            root,
            (int*[]){
                (int[]){1},
                (int[]){2, 3},
                (int[]){4, 5, 6, 7}
            },
            3,
            (int[]){1, 2, 4});


    /* Test 6: LeetCode Example */

    root = newNode(3);
    root->left = newNode(9);
    root->right = newNode(20);
    root->right->left = newNode(15);
    root->right->right = newNode(7);

    runTest("LeetCode Example",
            root,
            (int*[]){
                (int[]){3},
                (int[]){9, 20},
                (int[]){15, 7}
            },
            3,
            (int[]){1, 2, 2});


    /* Test 7: Left Skewed Tree */

    root = newNode(1);
    root->left = newNode(2);
    root->left->left = newNode(3);
    root->left->left->left = newNode(4);
    root->left->left->left->left = newNode(5);

    runTest("Left Skewed Tree",
            root,
            (int*[]){
                (int[]){1},
                (int[]){2},
                (int[]){3},
                (int[]){4},
                (int[]){5}
            },
            5,
            (int[]){1, 1, 1, 1, 1});


    /* Test 8: Sparse Binary Tree */

    root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->right = newNode(4);
    root->right->left = newNode(5);
    root->left->right->left = newNode(6);

    runTest("Sparse Binary Tree",
            root,
            (int*[]){
                (int[]){1},
                (int[]){2, 3},
                (int[]){4, 5},
                (int[]){6}
            },
            4,
            (int[]){1, 2, 2, 1});


    /* Test 9: Negative and Duplicate Values */

    root = newNode(0);
    root->left = newNode(-1);
    root->right = newNode(-1);
    root->left->left = newNode(0);
    root->right->right = newNode(-5);

    runTest("Negative and Duplicate Values",
            root,
            (int*[]){
                (int[]){0},
                (int[]){-1, -1},
                (int[]){0, -5}
            },
            3,
            (int[]){1, 2, 2});


    /* Test 10: Mixed Depth Tree */

    root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);

    root->left->left = newNode(4);
    root->left->right = newNode(5);
    root->right->right = newNode(6);

    root->left->left->right = newNode(7);
    root->right->right->left = newNode(8);

    root->right->right->left->right = newNode(9);

    runTest("Mixed Depth Tree",
            root,
            (int*[]){
                (int[]){1},
                (int[]){2, 3},
                (int[]){4, 5, 6},
                (int[]){7, 8},
                (int[]){9}
            },
            5,
            (int[]){1, 2, 3, 2, 1});


    printf("\n================================\n");
    printf("Result: %d / %d Passed\n", passed, total);
    printf("================================\n");

    return passed == total ? EXIT_SUCCESS : EXIT_FAILURE;
}

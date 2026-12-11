
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct TreeNode
{
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};
bool isSameTree(struct TreeNode* p, struct TreeNode* q)
{

    //     if (root == NULL)
    //     return 0;

    // int leftDepth = maxDepth(root->left);
    // int rightDepth = maxDepth(root->right);
    
    // if (leftDepth > rightDepth)
    //     return leftDepth + 1;
    // else
    //     return rightDepth + 1;
    if(p==NULL||q==NULL)
    {
        if(p==NULL&&q==NULL)
            return true;
        else
            return false;
    }
    if(p->val!=q->val)
        return false;
    
    bool left=isSameTree(p->left,q->left);
    if(left==false)
        return false;
    bool right=isSameTree(p->right,q->right);
    if(right==false)
        return false;
    
    return true;
    // // Write your code here
    // struct TreeNode *queue1[100];
    // struct TreeNode *queue2[100];
    // int front=-1;
    // int rear=-1;
    // if(p==NULL||q==NULL)
    // {
    //     if(p==q)
    //         return true;
    //     else
    //         return false;
    // }
    // front=0;
    // queue1[front]=p;
    // queue2[front]=q;
    // rear=1;
    // if(queue1[front]->val!=queue2[front]->val)
    //     return false;
    // while(rear!=front)
    // {
        
    //     if(queue1[front]->left!=NULL||queue2[front]->left!=NULL)
    //     {
    //         if(queue1[front]->left!=NULL&&queue2[front]->left!=NULL)
    //         {
    //             if(queue1[front]->left->val==queue2[front]->left->val)
    //             {
    //                 queue1[rear]=queue1[front]->left;
    //                 queue2[rear]=queue2[front]->left;
    //                 rear++;   
    //             }
    //             else
    //                 return false;
    //         }
    //         else
    //             return false;
    //     }
    //     if(queue1[front]->right!=NULL||queue2[front]->right!=NULL)
    //     {
    //         if(queue1[front]->right!=NULL&&queue2[front]->right!=NULL)
    //         {
    //             if(queue1[front]->right->val==queue2[front]->right->val)
    //             {
    //                 queue1[rear]=queue1[front]->right;
    //                 queue2[rear]=queue2[front]->right;
    //                 rear++;
    //             }
    //             else
    //                 return false;
    //         }
    //         else
    //             return false;
    //     }

    //     front++;
        
            
    // }
    // return true;
}

struct TreeNode* createNode(int val)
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

void test(int id,
          struct TreeNode* p,
          struct TreeNode* q,
          bool expected)
{
    bool result = isSameTree(p, q);

    printf("Test %d\n", id);
    printf("Expected: %s\n", expected ? "true" : "false");
    printf("Result:   %s\n", result ? "true" : "false");
    printf("Status:   %s\n\n",
           result == expected ? "PASS" : "FAIL");

    freeTree(p);
    freeTree(q);
}

int main(void)
{
    struct TreeNode *p, *q;

    // Test 1: Identical trees
    p = createNode(1);
    p->left = createNode(2);
    p->right = createNode(3);

    q = createNode(1);
    q->left = createNode(2);
    q->right = createNode(3);

    test(1, p, q, true);


    // Test 2: Different structures
    p = createNode(1);
    p->left = createNode(2);

    q = createNode(1);
    q->right = createNode(2);

    test(2, p, q, false);


    // Test 3: Different values
    p = createNode(1);
    p->left = createNode(2);
    p->right = createNode(1);

    q = createNode(1);
    q->left = createNode(1);
    q->right = createNode(2);

    test(3, p, q, false);


    // Test 4: Both empty
    test(4, NULL, NULL, true);


    // Test 5: Only one tree is empty
    test(5, createNode(1), NULL, false);


    // Test 6: Only one tree is empty
    test(6, NULL, createNode(1), false);


    // Test 7: Identical single nodes
    test(7, createNode(5), createNode(5), true);


    // Test 8: Different single nodes
    test(8, createNode(5), createNode(6), false);


    // Test 9: Difference at a deeper level
    p = createNode(1);
    p->left = createNode(2);
    p->right = createNode(3);
    p->left->left = createNode(4);

    q = createNode(1);
    q->left = createNode(2);
    q->right = createNode(3);
    q->left->left = createNode(5);

    test(9, p, q, false);


    // Test 10: Identical unbalanced trees
    p = createNode(1);
    p->left = createNode(2);
    p->left->right = createNode(3);
    p->left->right->left = createNode(4);

    q = createNode(1);
    q->left = createNode(2);
    q->left->right = createNode(3);
    q->left->right->left = createNode(4);

    test(10, p, q, true);

    return 0;
}

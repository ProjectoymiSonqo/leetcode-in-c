
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 5000

struct ListNode {
    int val;
    struct ListNode *next;
};

/* ========================================
 * Your Solution
 * ======================================== */

struct ListNode* reverseList(struct ListNode* head)
{
    // TODO: Implement your solution here.
    // struct ListNode *current=head;
    // struct ListNode *stack[5000];
    // int top=-1;
    // if(head==NULL)
    //     return head;
    // while(current!=NULL)
    // {
    //     top++;
    //     stack[top]=current;
    //     current=current->next;
    // }
   
    // head=stack[top];
    // current=head;
    // while(top>0)
    // {
    //     top--;
    //     current->next=stack[top];
    //     current=current->next;
    // }
    // current->next=NULL;
    // return head;
    struct ListNode *prevstp=NULL;
    struct ListNode *currstp=head;
    struct ListNode *nextstp=NULL;
    while(currstp!=NULL)
    {
        nextstp=currstp->next;
        currstp->next=prevstp;
        prevstp=currstp;
        currstp=nextstp;
    }
    return prevstp;
    
}

/* ========================================
 * Test Utilities
 * ======================================== */

struct ListNode* createList(
    const int *values,
    int size,
    struct ListNode **originalNodes)
{
    struct ListNode *head = NULL;
    struct ListNode *tail = NULL;

    for(int i = 0; i < size; i++)
    {
        struct ListNode *node = malloc(sizeof(*node));

        if(node == NULL)
        {
            fprintf(stderr, "Memory allocation failed\n");

            while(head != NULL)
            {
                struct ListNode *next = head->next;
                free(head);
                head = next;
            }

            exit(EXIT_FAILURE);
        }

        node->val = values[i];
        node->next = NULL;

        originalNodes[i] = node;

        if(head == NULL)
            head = node;
        else
            tail->next = node;

        tail = node;
    }

    return head;
}

void printList(struct ListNode *head, int limit)
{
    int count = 0;

    while(head != NULL && count < limit)
    {
        printf("%d -> ", head->val);

        head = head->next;
        count++;
    }

    if(head == NULL)
        printf("NULL\n");
    else
        printf("... (unexpected extra nodes or cycle)\n");
}

int compareList(
    struct ListNode *result,
    const int *expected,
    struct ListNode **originalNodes,
    int size)
{
    struct ListNode *current = result;

    for(int i = 0; i < size; i++)
    {
        if(current == NULL)
        {
            printf("Error: List ended too early\n");
            return 0;
        }

        if(current->val != expected[i])
        {
            printf("Error: Incorrect value at index %d\n", i);
            return 0;
        }

        if(current != originalNodes[size - 1 - i])
        {
            printf("Error: Incorrect node address at index %d\n", i);
            return 0;
        }

        current = current->next;
    }

    if(current != NULL)
    {
        printf("Error: Extra nodes or cycle detected\n");
        return 0;
    }

    return 1;
}

int runTest(
    int testNumber,
    const char *description,
    const int *input,
    const int *expected,
    int size)
{
    struct ListNode *originalNodes[MAX_NODES];

    struct ListNode *head =
        createList(input, size, originalNodes);

    printf("\n========================================\n");
    printf("Test %02d: %s\n", testNumber, description);
    printf("========================================\n");

    printf("Input:    ");
    printList(head, 20);

    struct ListNode *result = reverseList(head);

    printf("Output:   ");
    printList(result, 20);

    printf("Expected: ");

    int printSize = size < 20 ? size : 20;

    for(int i = 0; i < printSize; i++)
        printf("%d -> ", expected[i]);

    printf("%s\n", size > 20 ? "..." : "NULL");

    int passed = compareList(
        result,
        expected,
        originalNodes,
        size
    );

    printf("Result:   %s\n", passed ? "PASS" : "FAIL");

    /*
     * Free original nodes individually.
     * Do not follow next pointers because the
     * solution may have created a cycle or
     * disconnected some nodes.
     */
    for(int i = 0; i < size; i++)
        free(originalNodes[i]);

    return passed;
}

/* ========================================
 * Main
 * ======================================== */

int main(void)
{
    int passed = 0;
    int total = 0;

    // Test 1: Empty List
    passed += runTest(
        ++total, "Empty List",
        NULL, NULL, 0
    );

    // Test 2: Single Node
    int input2[] = {1};
    int expected2[] = {1};

    passed += runTest(
        ++total, "Single Node",
        input2, expected2, 1
    );

    // Test 3: Two Nodes
    int input3[] = {1, 2};
    int expected3[] = {2, 1};

    passed += runTest(
        ++total, "Two Nodes",
        input3, expected3, 2
    );

    // Test 4: Three Nodes
    int input4[] = {1, 2, 3};
    int expected4[] = {3, 2, 1};

    passed += runTest(
        ++total, "Three Nodes",
        input4, expected4, 3
    );

    // Test 5: Standard Example
    int input5[] = {1, 2, 3, 4, 5};
    int expected5[] = {5, 4, 3, 2, 1};

    passed += runTest(
        ++total, "Standard Example",
        input5, expected5, 5
    );

    // Test 6: Negative Values
    int input6[] = {-1, -2, -3, -4};
    int expected6[] = {-4, -3, -2, -1};

    passed += runTest(
        ++total, "Negative Values",
        input6, expected6, 4
    );

    // Test 7: Duplicate Values
    int input7[] = {1, 1, 2, 2, 3, 3};
    int expected7[] = {3, 3, 2, 2, 1, 1};

    passed += runTest(
        ++total, "Duplicate Values",
        input7, expected7, 6
    );

    // Test 8: All Values Identical
    int input8[] = {7, 7, 7, 7};
    int expected8[] = {7, 7, 7, 7};

    passed += runTest(
        ++total, "All Values Identical",
        input8, expected8, 4
    );

    // Test 9: Boundary Values
    int input9[] = {-5000, 0, 5000, -1, 1};
    int expected9[] = {1, -1, 5000, 0, -5000};

    passed += runTest(
        ++total, "Boundary Values",
        input9, expected9, 5
    );

    // Test 10: Maximum Node Count
    int input10[MAX_NODES];
    int expected10[MAX_NODES];

    for(int i = 0; i < MAX_NODES; i++)
    {
        input10[i] = i;
        expected10[i] = MAX_NODES - 1 - i;
    }

    passed += runTest(
        ++total, "Maximum Size - 5000 Nodes",
        input10, expected10, MAX_NODES
    );

    printf("\n========================================\n");
    printf("Final Result: %d / %d Passed\n", passed, total);
    printf("========================================\n");

    return passed == total ? EXIT_SUCCESS : EXIT_FAILURE;
}

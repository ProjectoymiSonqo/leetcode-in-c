
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

struct ListNode{
    int val;
    struct ListNode *next;
};
void freespace(int tablesize,struct ListNode ***ptable)
{
    if(ptable == NULL || *ptable == NULL)
        return;
    struct ListNode **table = *ptable;
    for(int i=0;i<tablesize;i++)
    {
        struct ListNode *current=table[i];
        while(current!=NULL)
        {
            struct ListNode *nextnode=current->next;
            free(current);
            current=nextnode;
        }
        
    }
    free(table);   
    *ptable=NULL; 
}
bool containsDuplicate(int* nums, int numsSize)
{
    // Write your code here.
    bool result=false;
    int tablesize=numsSize*2+1;
    struct ListNode **table=calloc(tablesize,sizeof(struct ListNode *));
    if(table==NULL)
    {
        return false;
    }
    int index;
    for(int i=0;i<numsSize&&result==false;i++)
    {
        index=nums[i]%tablesize;
        if(index<0)
            index=index+tablesize;
        struct ListNode *current=table[index];
        while(current!=NULL)
        {
            if(current->val==nums[i])
            {
                result=true;
                break;
            }
            current=current->next;    
        }
        if(result==false)
        {
            struct ListNode *newnode=malloc(sizeof(struct ListNode));
            if(newnode==NULL)
            {
                freespace(tablesize,&table);
                // for(int i=0;i<tablesize;i++)
                // {
                //     struct ListNode *current=table[i];
                //     while(current!=NULL)
                //     {
                //         struct ListNode *nextnode=current->next;
                //         free(current);
                //         current=nextnode;
                //     }
                // }
                // free(table);
                return false;
            }
            newnode->val=nums[i];
            newnode->next=table[index];
            table[index]=newnode;
        }
    }
    freespace(tablesize,&table);
    // for(int i=0;i<tablesize;i++)
    // {
    //     struct ListNode *current=table[i];
    //     while(current!=NULL)
    //     {
    //         struct ListNode *nextnode=current->next;
    //         free(current);
    //         current=nextnode;
    //     }
        
    // }
    // free(table);
    return result;

}

typedef struct {
    int* nums;
    int numsSize;
    bool expected;
} TestCase;

int main(void)
{
    int nums1[] = {1, 2, 3, 1};
    int nums2[] = {1, 2, 3, 4};
    int nums3[] = {1, 1, 1, 3, 3, 4, 3, 2, 4, 2};
    int nums4[] = {1};
    int nums5[] = {1, 1};
    int nums6[] = {1, 2};
    int nums7[] = {-1, -2, -3, -1};
    int nums8[] = {-1, 0, 1};
    int nums9[] = {0, 0};
    int nums10[] = {0, 1, 2, 3, 4, 0};
    int nums11[] = {1000000000, -1000000000};
    int nums12[] = {1000000000, 0, 1000000000};
    int nums13[] = {-1000000000, 0, -1000000000};
    int nums14[] = {5, 4, 3, 2, 1};
    int nums15[] = {7, 7, 7, 7, 7};

    TestCase tests[] = {
        {nums1, 4, true},
        {nums2, 4, false},
        {nums3, 10, true},
        {nums4, 1, false},
        {nums5, 2, true},
        {nums6, 2, false},
        {nums7, 4, true},
        {nums8, 3, false},
        {nums9, 2, true},
        {nums10, 6, true},
        {nums11, 2, false},
        {nums12, 3, true},
        {nums13, 3, true},
        {nums14, 5, false},
        {nums15, 5, true}
    };

    int total = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;

    for (int i = 0; i < total; i++)
    {
        printf("Test Case %d: [", i + 1);

        for (int j = 0; j < tests[i].numsSize; j++)
        {
            printf("%d", tests[i].nums[j]);

            if (j < tests[i].numsSize - 1)
                printf(", ");
        }

        printf("]\n");

        bool result = containsDuplicate(
            tests[i].nums,
            tests[i].numsSize
        );

        bool success = result == tests[i].expected;

        printf("Expected: %s\n",
               tests[i].expected ? "true" : "false");

        printf("Result:   %s\n",
               result ? "true" : "false");

        printf("Status:   %s\n\n",
               success ? "PASS" : "FAIL");

        if (success)
            passed++;
    }

    printf("========================================\n");
    printf("Stress Tests\n");
    printf("========================================\n");

    int size = 100000;
    int* large = malloc(size * sizeof(*large));

    if (large == NULL)
        return EXIT_FAILURE;

    for (int i = 0; i < 2; i++)
    {
        // Reset array before each test
        for (int j = 0; j < size; j++)
            large[j] = j;

        bool expected = (i == 1);

        // Add a duplicate at the end
        if (expected)
            large[size - 1] = 0;

        clock_t start = clock();

        bool result = containsDuplicate(large, size);

        clock_t end = clock();

        double elapsed =
            (double)(end - start) / CLOCKS_PER_SEC;

        bool success = result == expected;

        printf("Stress Test %d: %d elements\n",
               i + 1, size);

        printf("Expected: %s\n",
               expected ? "true" : "false");

        printf("Result:   %s\n",
               result ? "true" : "false");

        printf("Time:     %.6f seconds\n", elapsed);

        printf("Status:   %s\n\n",
               success ? "PASS" : "FAIL");

        if (success)
            passed++;
    }

    free(large);

    total += 2;

    printf("========================================\n");
    printf("Test Results: %d / %d passed\n", passed, total);
    printf("========================================\n");

    return passed == total ? EXIT_SUCCESS : EXIT_FAILURE;
}

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

int hIndex(int* citations, int citationsSize)
{
    // Write your code here.
    int count=0;
    int target=1;
    while(1)
    {
        count=0;
        for(int i=0;i<citationsSize;i++)
        {
            if(citations[i]>=target)
            {
                count++;
            }
            if(count>=target)
            {
                break;
            }
        }
        if(count<target)
        {
            return target-1;
        }
        else
            target++;
    }
    
}

void runTest(int testID, int* citations, int size, int expected)
{
    printf("Test Case %02d: [", testID);

    for (int i = 0; i < size; i++)
    {
        printf("%d", citations[i]);

        if (i < size - 1)
            printf(", ");
    }

    printf("]\n");

    int result = hIndex(citations, size);

    printf("Expected: %d\n", expected);
    printf("Result:   %d\n", result);
    printf("Status:   %s\n\n",
           result == expected ? "PASS" : "FAIL");
}

int main(void)
{
    int test1[]  = {3, 0, 6, 1, 5};
    int test2[]  = {1, 3, 1};
    int test3[]  = {9, 7, 6, 4, 2, 1};
    int test4[]  = {0, 1, 2, 3, 4, 5};
    int test5[]  = {10, 10, 10};
    int test6[]  = {0, 0, 0, 0};
    int test7[]  = {0};
    int test8[]  = {100};
    int test9[]  = {4, 4, 4, 4};
    int test10[] = {2, 2, 2, 2, 2};
    int test11[] = {100, 0, 0, 0, 0};
    int test12[] = {11, 15, 8, 7, 9, 10, 6, 5};

    runTest(1,  test1,  ARRAY_SIZE(test1),  3);
    runTest(2,  test2,  ARRAY_SIZE(test2),  1);
    runTest(3,  test3,  ARRAY_SIZE(test3),  4);
    runTest(4,  test4,  ARRAY_SIZE(test4),  3);
    runTest(5,  test5,  ARRAY_SIZE(test5),  3);
    runTest(6,  test6,  ARRAY_SIZE(test6),  0);
    runTest(7,  test7,  ARRAY_SIZE(test7),  0);
    runTest(8,  test8,  ARRAY_SIZE(test8),  1);
    runTest(9,  test9,  ARRAY_SIZE(test9),  4);
    runTest(10, test10, ARRAY_SIZE(test10), 2);
    runTest(11, test11, ARRAY_SIZE(test11), 1);
    runTest(12, test12, ARRAY_SIZE(test12), 7);

    return 0;
}
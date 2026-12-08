
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int jump(int* nums, int numsSize)
{
    // Write your code here
    
    int checkpoint=0;
    int weightpoint=0;
    int weight=nums[weightpoint];
    int step=0;
    // int range=nums[checkpoint];
    if(numsSize-1==0)
        return 0;
    int move=1;
    while(1)
    {
        if(weight>=numsSize-1)
            return move;

        checkpoint=weightpoint;
        weight=0;
        weightpoint=0;
        
        for(int i=checkpoint+1;i<=checkpoint+nums[checkpoint]&&i<numsSize;i++)
        {
            if(i+nums[i]>=weight)
            {
                weight=i+nums[i];
                weightpoint=i;
            }
        }
        move++;
    }
    
}

void test(int* nums, int numsSize, int expected)
{
    int result = jump(nums, numsSize);

    printf("Input: [");

    for (int i = 0; i < numsSize; i++)
    {
        printf("%d", nums[i]);

        if (i < numsSize - 1)
            printf(", ");
    }

    printf("]\n");

    printf("Expected: %d\n", expected);
    printf("Result:   %d\n", result);
    printf("Status:   %s\n\n",
           result == expected ? "PASS" : "FAIL");
}

int main(void)
{
    int nums1[]  = {2, 3, 1, 1, 4};
    int nums2[]  = {2, 3, 0, 1, 4};
    int nums3[]  = {0};
    int nums4[]  = {1, 0};
    int nums5[]  = {5, 0, 0, 0};
    int nums6[]  = {1, 1, 1, 1, 1};
    int nums7[]  = {2, 0, 2, 0, 1};
    int nums8[]  = {3, 5, 3, 2, 0, 0, 1, 0};
    int nums9[]  = {3, 5, 4, 3, 0, 0, 1, 0};
    int nums10[] = {3, 3, 3, 3, 0, 0, 1, 0};
    int nums11[] = {2, 4, 0, 0, 0, 1};
    int nums12[] = {4, 1, 1, 3, 1, 1, 1};

    test(nums1,  5, 2);
    test(nums2,  5, 2);
    test(nums3,  1, 0);
    test(nums4,  2, 1);
    test(nums5,  4, 1);
    test(nums6,  5, 4);
    test(nums7,  5, 2);
    test(nums8,  8, 3);
    test(nums9,  8, 3);
    test(nums10, 8, 3);
    test(nums11, 6, 2);
    test(nums12, 7, 2);

    return 0;
}

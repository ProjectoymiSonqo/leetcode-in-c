
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


bool canJump(int* nums, int numsSize)
{
    // Write your code here
    int checkpoint=0;
    int range=nums[checkpoint];
    int large_weight=nums[0];//=nums[i]+i;
    int large=0;
    int size=numsSize-1;


    while(1)
    {
        if(large_weight>=size)
            return true;


        checkpoint=large;
        range=nums[checkpoint];
        if(nums[checkpoint]==0)
            break;
        for(int i=checkpoint+1;i <= checkpoint + range &&i<numsSize;i++)
        {
            if(i+nums[i]>=large_weight)
            {
                large_weight=i+nums[i];
                large=i;

            }
        }
    }
    return false;
}

void test(int* nums, int numsSize, bool expected)
{
    bool result = canJump(nums, numsSize);

    printf("Input: [");
    for (int i = 0; i < numsSize; i++)
    {
        printf("%d", nums[i]);

        if (i < numsSize - 1)
            printf(", ");
    }
    printf("]\n");

    printf("Expected: %s\n", expected ? "true" : "false");
    printf("Result:   %s\n", result ? "true" : "false");
    printf("Status:   %s\n\n",
           result == expected ? "PASS" : "FAIL");
}

int main(void)
{
    int nums1[] = {2, 3, 1, 1, 4};
    int nums2[] = {3, 2, 1, 0, 4};
    int nums3[] = {0};
    int nums4[] = {0, 1};
    int nums5[] = {2, 0, 0};
    int nums6[] = {1, 1, 1, 1};
    int nums7[] = {1, 0, 1};
    int nums8[] = {5, 0, 0, 0};
    int nums9[] = {2, 0, 2, 0, 1};
    int nums10[] = {1, 2, 0, 1, 0, 1};

    test(nums1, 5, true);
    test(nums2, 5, false);
    test(nums3, 1, true);
    test(nums4, 2, false);
    test(nums5, 3, true);
    test(nums6, 4, true);
    test(nums7, 3, false);
    test(nums8, 4, true);
    test(nums9, 5, true);
    test(nums10, 6, false);

    return 0;
}

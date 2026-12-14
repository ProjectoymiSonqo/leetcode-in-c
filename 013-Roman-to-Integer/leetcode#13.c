#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int romanToInt(char* s)
{
    // Write your code here.
    int sum=0;
    for(int i=0;s[i]!='\0';i++)
    {
        if(s[i]=='I')
        {
            if(s[i+1]=='V')
            {
                i++;
                sum=sum+4;
            }
            else if(s[i+1]=='X')
            {
                i++;
                sum=sum+9;
            }
            else
            {
                sum=sum+1;
            }
        }
        else if(s[i]=='X')
        {
            if(s[i+1]=='L')
            {
                i++;
                sum=sum+40;
            }
            else if(s[i+1]=='C')
            {
                i++;
                sum=sum+90;
            }
            else
            {
                sum=sum+10;
            }
        }        
        else if(s[i]=='C')
        {
            if(s[i+1]=='D')
            {
                i++;
                sum=sum+400;
            }
            else if(s[i+1]=='M')
            {
                i++;
                sum=sum+900;
            }
            else
            {
                sum=sum+100;
            }
        }
        else if(s[i]=='V')
        {
            sum=sum+5;
        }
        else if(s[i]=='L')
        {
            sum=sum+50;
        }
        else if(s[i]=='D')
        {
            sum=sum+500;
        }
        else if(s[i]=='M')
        {
            sum=sum+1000;
        }
    }
    return sum;
}

typedef struct {
    char* input;
    int expected;
} TestCase;

int main(void)
{
    TestCase tests[] = {
        // Basic cases
        {"I", 1},
        {"V", 5},
        {"X", 10},
        {"L", 50},
        {"C", 100},
        {"D", 500},
        {"M", 1000},

        // Addition cases
        {"III", 3},
        {"VIII", 8},
        {"LVIII", 58},
        {"MDCLXVI", 1666},

        // Subtraction cases
        {"IV", 4},
        {"IX", 9},
        {"XL", 40},
        {"XC", 90},
        {"CD", 400},
        {"CM", 900},

        // Mixed cases
        {"XIV", 14},
        {"XIX", 19},
        {"XLIX", 49},
        {"XCIX", 99},
        {"MCMXCIV", 1994},
        {"MMXXVI", 2026},

        // Boundary cases
        {"MMMCMXCIX", 3999},
        {"MMMDCCCLXXXVIII", 3888}
    };

    int total = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;

    for (int i = 0; i < total; i++)
    {
        int result = romanToInt(tests[i].input);
        int expected = tests[i].expected;

        if (result == expected)
        {
            printf("[PASS] ");
            passed++;
        }
        else
        {
            printf("[FAIL] ");
        }

        printf("Input: %-16s Expected: %4d, Result: %4d\n",
               tests[i].input, expected, result);
    }

    printf("\n========================================\n");
    printf("Test Results: %d / %d passed\n", passed, total);
    printf("========================================\n");

    return passed == total ? EXIT_SUCCESS : EXIT_FAILURE;
}
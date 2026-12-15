
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* intToRoman(int num)
{
    // Write your code here.
    int table[13]={0};
    int length=0;
    int thous=num/1000;
    int hundr=(num/100)-(thous*10);
    int tens=(num/10)-(thous*100)-(hundr*10);
    int ones=num-(thous*1000)-(hundr*100)-(tens*10);
    if(thous+hundr+tens+ones==0)
        return NULL;
    if(thous!=0)
    {
        table[0]=thous;
        length=length+thous;
    }
    if(hundr!=0)
    {
        if(hundr<5)
        {
            if(hundr==4)
            {
                table[3]=1;
                length=length+2;
            }
            else
            {
                table[4]=hundr;
                length=length+hundr;
            }
        }
        else
        {
            if(hundr==9)
            {
                table[1]=1;
                length=length+2;
            }
            else
            {
                table[2]=1;
                table[4]=hundr-5;
                length=length+1+hundr-5;
            }
        }
    }
    if(tens!=0)
    {
        if(tens<5)
        {
            if(tens==4)
            {
                table[7]=1;
                length=length+2;
            }
            else
            {
                table[8]=tens;
                length=length+tens;
            }
        }
        else
        {
            if(tens==9)
            {
                table[5]=1;
                length=length+2;
            }
            else
            {
                table[6]=1;
                table[8]=tens-5;
                length=length+1+tens-5;
            }
        }
    }
    if(ones!=0)
    {
        if(ones<5)
        {
            if(ones==4)
            {
                table[11]=1;
                length=length+2;
            }
            else
            {
                table[12]=ones;
                length=length+ones;
            }
        }
        else
        {
            if(ones==9)
            {
                table[9]=1;
                length=length+2;
            }
            else
            {
                table[10]=1;
                table[12]=ones-5;
                length=length+1+ones-5;
            }
        }
    }

    
    char *Roman=malloc((length+1)*sizeof(char));
    int Rompos=0;
    const char *symbol[13] = {
    "M", "CM", "D", "CD", "C",
    "XC", "L", "XL", "X",
    "IX", "V", "IV", "I"
    };
    for (int i = 0; i < 13; i++)
    {
        int symbolLen = strlen(symbol[i]);
        for (int j = 0; j < table[i]; j++)
        {
            memcpy(Roman + Rompos, symbol[i], symbolLen);
            Rompos += symbolLen;
        }
    }

    Roman[Rompos] = '\0';

    return Roman;
    

}

/* ================= Test Environment ================= */

typedef struct
{
    int num;
    const char* expected;
} TestCase;

int main(void)
{
    TestCase tests[] =
    {
        {1,    "I"},
        {3,    "III"},
        {4,    "IV"},
        {5,    "V"},
        {8,    "VIII"},
        {9,    "IX"},
        {10,   "X"},
        {14,   "XIV"},
        {19,   "XIX"},
        {40,   "XL"},
        {49,   "XLIX"},
        {58,   "LVIII"},
        {90,   "XC"},
        {99,   "XCIX"},
        {100,  "C"},
        {400,  "CD"},
        {444,  "CDXLIV"},
        {500,  "D"},
        {900,  "CM"},
        {999,  "CMXCIX"},
        {1000, "M"},
        {1994, "MCMXCIV"},
        {2026, "MMXXVI"},
        {2421, "MMCDXXI"},
        {3749, "MMMDCCXLIX"},
        {3888, "MMMDCCCLXXXVIII"},
        {3999, "MMMCMXCIX"}
    };

    int testCount = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;

    for (int i = 0; i < testCount; i++)
    {
        char* result = intToRoman(tests[i].num);

        int success =
            result != NULL &&
            strcmp(result, tests[i].expected) == 0;

        printf("Test Case %02d: %d\n",
               i + 1, tests[i].num);

        printf("Expected: %s\n", tests[i].expected);
        printf("Result:   %s\n",
               result != NULL ? result : "(null)");
        printf("Status:   %s\n",
               success ? "PASS" : "FAIL");

        printf("--------------------------------\n");

        if (success)
            passed++;

        free(result);
    }

    printf("Total:  %d\n", testCount);
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", testCount - passed);

    return 0;
}

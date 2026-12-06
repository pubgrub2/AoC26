#include "../common/getdata.h"
#include <stdio.h>
#include <stdlib.h>

int comp(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y)
        return 1;
    if (x > y)
        return -1;
    return 0;
}

int main(int argc, char *argv[])
{
    size_t lineCount;
    char **data = getData(argc, argv, &lineCount, 1);
    int resultBig;
    int resultSmall;

    int counter[1000] = {0};

    int biggest[3][2] = {0};
    int smallest[3][2] = {0};

    smallest[0][1] = 1000;
    smallest[1][1] = 1000;
    smallest[2][1] = 1000;

    for (int i = 0; i < lineCount; i++)
    {
        char* cycleData = data[i];

        int value = atoi(cycleData);

        if (value < 0 || value >= 1000) {
            printf("Invalid value: %s\n", cycleData);
            return 1;
        }

        counter[value]++;

        
    }

    for (int i = 0; i < sizeof(counter)/sizeof(int); i++)
    {
        int size = counter[i];

        if (size > biggest[2][1])
        {
            biggest[2][0] = i;
            biggest[2][1] = size;
        }
        else
        {
            continue;
        }

        if (biggest[2][1] > biggest[1][1])
        {
            biggest[2][1] ^= biggest[1][1];
            biggest[1][1] ^= biggest[2][1];
            biggest[2][1] ^= biggest[1][1];

            biggest[2][0] ^= biggest[1][0];
            biggest[1][0] ^= biggest[2][0];
            biggest[2][0] ^= biggest[1][0];
        }

        if (biggest[1][1] > biggest[0][1])
        {
            biggest[1][1] ^= biggest[0][1];
            biggest[0][1] ^= biggest[1][1];
            biggest[1][1] ^= biggest[0][1];

            biggest[1][0] ^= biggest[0][0];
            biggest[0][0] ^= biggest[1][0];
            biggest[1][0] ^= biggest[0][0];
        }

    }

    for (int i = 100; i < sizeof(counter)/sizeof(int); i++)
    {
        int size = counter[i];

        if (size < smallest[2][1] && size != 0)
        {
            smallest[2][0] = i;
            smallest[2][1] = size;
        }
        else
        {
            continue;
        }

        if (smallest[2][1] < smallest[1][1])
        {
            smallest[2][1] ^= smallest[1][1];
            smallest[1][1] ^= smallest[2][1];
            smallest[2][1] ^= smallest[1][1];

            smallest[2][0] ^= smallest[1][0];
            smallest[1][0] ^= smallest[2][0];
            smallest[2][0] ^= smallest[1][0];
        }

        if (smallest[1][1] < smallest[0][1])
        {
            smallest[1][1] ^= smallest[0][1];
            smallest[0][1] ^= smallest[1][1];
            smallest[1][1] ^= smallest[0][1];

            smallest[1][0] ^= smallest[0][0];
            smallest[0][0] ^= smallest[1][0];
            smallest[1][0] ^= smallest[0][0];
        }

    }


    resultBig = biggest[0][0] * biggest[1][0] * biggest[2][0];

    resultSmall = smallest[0][0] * smallest[1][0] * smallest[2][0];

    printf("The result for biggest common is: %d\n", resultBig);
    printf("The result for small common is: %d\n", resultSmall);

    return 0;

}
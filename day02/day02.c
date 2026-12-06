#include "../common/getdata.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int comp(const void *a, const void *b) {
    char x = *(const char *)a;
    char y = *(const char *)b;

    if (x == '0' && y > '0')
        return -1;
    if (y == '0' && x > '0')
        return 1;
    if (x > y)
        return -1;
    if (x < y)
        return 1;
    return 0;
}

char convertChar(char x)
{
    switch(x)
    {
        case 'r':
            return '0';
        case 'o':
            return '1';
        case 'y':
            return '2';
        case 'g':
            return '3';
        case 'b':
            return '4';
        case 'v':
            return '5';
        default:
            return '\0';

    }
}

void evalRoute(char* route, int* counter)
{
    size_t strlenCache = strlen(route);
    for (int i = 0; i < strlenCache - 1; i++)
    {
        int currentPos = route[i];
        int targetPos = route[i + 1];

        int diff = targetPos - currentPos;

        if (diff > 5 || diff < -5)
        {
            fprintf(stderr, "Error diff is out of range: %d", diff);
        }

        if (diff > 0)
        {
            *counter += diff;
        }
        else
        {
            *counter += diff + 6;
        }
    }
}

int main(int argc, char *argv[])
{
    size_t lineCount;
    char ** dataInitial;
    char * data;
    size_t dataLength;
    char * numbers1;
    char * numbers2;
    char startAt = 'r';
    int *totalSteps;

    dataInitial = getData(argc, argv, &lineCount, 1);

    data = *dataInitial;

    free(dataInitial);
    dataInitial = NULL;

    dataLength = strlen(data);

    numbers1 = calloc(dataLength + 1, sizeof(char));
    numbers2 = calloc(dataLength + 1, sizeof(char));

    numbers1[0] = convertChar(startAt);
    numbers2[0] = convertChar(startAt);

    for (int i = 0; i < dataLength; i++)
    {   
        char x = data[i];

        numbers1[i+1] = convertChar(x);
        numbers2[i+1] = convertChar(x);
    }

    free(data);
    data = NULL;

    totalSteps = calloc(1, sizeof(int));

    evalRoute(numbers1, totalSteps);

    free(numbers1);
    numbers1 = NULL;

    printf("-- Problem 1 --\nTotal steps: %d\n\n", *totalSteps);

    *totalSteps = 0;

    qsort(numbers2, strlen(numbers2), sizeof(char), comp);

    evalRoute(numbers2, totalSteps);

    free(numbers2);
    numbers2 = NULL;

    printf("-- Problem 2 --\nTotal steps: %d\n\n", *totalSteps);

    free(totalSteps);
    totalSteps = NULL;

    return 0;
}


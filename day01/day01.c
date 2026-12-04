#include "../common/getdata.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    int lineCount;
    char **data = getData(argc, argv, &lineCount);

    fprintf(stdout, "Line count %d", lineCount);

    return 0;

}
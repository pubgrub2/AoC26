#include <stdio.h>
#include <stdlib.h>

char ** getData(int argc, char *argv[], size_t *lineCount, int assumeVersion){

    int dataVersion = -1;
    char dataSourceFileName[11];
    char tempDataNumberString[3];
    char readChar;
    char** arrayPointer;
    char* stringPointer;


    if (assumeVersion != 0) dataVersion = assumeVersion;
    else if (argc == 1)
    {
        fputs("No data version specified. Please enter data version (1-99):", stdout);
        if (scanf("%d", &dataVersion) != 1){
            fprintf(stderr, "Invalid input\n");
            return arrayPointer;
        }
        if (dataVersion < 1 || dataVersion > 99){
            fprintf(stderr, "Invalid input, needs to be between 1 and 99");
            return arrayPointer;
        }
    }
    else if (argc == 2)
    {
        dataVersion = atoi(argv[1]);
        printf("Using data version: %d", dataVersion);
    }
    else
    {
        fprintf(stderr, "Invalid arguments");
        return arrayPointer;
    }
    
    sprintf(tempDataNumberString, "%02d", dataVersion);
    sprintf(dataSourceFileName, "data%s.dat", tempDataNumberString);

    FILE *fp = fopen(dataSourceFileName, "r");
    if (fp == NULL){
        printf("Unable to open file.\n");
        return arrayPointer;
    }

    // while(1)
    // {
    //     int stringCount = 0;
    //     char readChar;

    //     // initial buffer and buffer size initialization
    //     int arrayBufferSize = 1;
    //     malloc(arrayBufferSize * sizeof(char*));

    //     while ((readChar = fgetc(fp)) != EOF)
    //     {
    //         if (readChar == "\n")
    //         {
    //             // write pointer to array
    //         }
    //     };



    // }

    size_t stringcount = 0;
    int charcount = 0;
    
    // initial buffer and buffer size initialization
    int arrayBufferSize = 1;
    arrayPointer = malloc(arrayBufferSize * sizeof(char*));

    int stringBufferSize = 8;
    stringPointer = malloc(stringBufferSize * sizeof(char));

    while ((readChar = fgetc(fp)) != EOF)
    {

        // check for memory allocation and reallocate if required
        if (charcount >= stringBufferSize)
        {
            stringBufferSize = stringBufferSize * 2;
            stringPointer = realloc(stringPointer, stringBufferSize * sizeof(char));
        }
        
        stringPointer[charcount] = readChar;
        charcount++;

        if (readChar == '\n')
        {

            // check for memory allocation and reallocate if required
            if (stringcount >= arrayBufferSize)
            {
                arrayBufferSize = arrayBufferSize * 2;
                arrayPointer = realloc(arrayPointer, arrayBufferSize * sizeof(char*));
            }

            // add terminator
            stringPointer[charcount] = '\0';
            
            // save to array
            arrayPointer[stringcount] = stringPointer;
            stringcount++;

            // reallocate string memory
            charcount = 0;
            stringBufferSize = 8;
            stringPointer = malloc(stringBufferSize * sizeof(char));
        }

    }

    fclose(fp);

    *lineCount = stringcount;

    return arrayPointer;

}
#include "../common/getdata.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    size_t *lineCount;
    char **data;
    size_t gridWidth;
    size_t gridHeight;
    size_t gridProduct;
    size_t foundSquaresCount = 0;

    lineCount = malloc(sizeof(size_t));

    data = getData(argc, argv, lineCount, 1);

    gridHeight = *lineCount;
    gridWidth = strlen(data[0]) - 1;
    gridProduct = gridHeight * gridWidth;

    free(lineCount);
    lineCount = NULL;

    printf("Map height: %d | Map width: %d\n", gridHeight, gridWidth);

    // run through every row
    for (size_t y = 0; y < gridHeight; y++)
    {
        // get current row for processing
        char *row = data[y];

        // run through every character in row
        for (size_t x = 0; x < gridWidth; x++)
        {

            // get char
            char loc = row[x];

            if (loc != '#')
                continue;
            
            // IF CHAR IS #

            // search for next tree
            for (size_t searchX = x + 1; searchX < gridWidth; searchX++)
            {
                size_t xOffset = searchX - x;

                char *searchRow;

                if (row[searchX] != '#')
                    continue;

                // IF SEARCH CHAR IS #
                
                // check to see if in bounds
                if (y + xOffset >= gridHeight)
                    continue;
                
                searchRow = data[y + xOffset];

                if (searchRow[x] == '#' && searchRow[searchX] == '#')
                {
                    // SAVE SQUARE LOGIC

                    foundSquaresCount++;
                }
            }
        }
    }

    printf("Squares counted part 1: %d\n", foundSquaresCount);

    foundSquaresCount = 0;

    // run through every row
    for (size_t y = 0; y < gridHeight; y++)
    {
        // get current row for processing
        char *row = data[y];

        // run through every character in row
        for (size_t x = 0; x < gridWidth; x++)
        {

            // get char
            char loc = row[x];

            if (loc != '#')
                continue;
            
            // IF CHAR IS #

            // search for next tree

            size_t searchY = y;
            for (size_t searchX = x + 1; searchX + searchY * gridWidth < gridProduct; searchX++)
            {
                if (searchX == gridWidth)
                {
                    searchX = x + 1;
                    searchY += 1;
                }

                size_t xOffset = searchX - x;
                size_t yOffset = searchY - y;

                char *searchRow = data[searchY];

                char selected = searchRow[searchX];

                if (selected != '#')
                    continue;

                size_t spot1X = x + xOffset - yOffset;
                size_t spot1Y = y + xOffset + yOffset;

                size_t spot2X = x - yOffset;
                size_t spot2Y = y + xOffset;

                if (spot1X < 0 || spot1X >= gridWidth || spot1Y < 0 || spot1Y >= gridHeight || data[spot1Y][spot1X] != '#')
                    continue;

                if (spot2X < 0 || spot2X >= gridWidth || spot2Y < 0 || spot2Y >= gridHeight || data[spot2Y][spot2X] != '#')
                    continue;

                foundSquaresCount++;
            }
        }
    }

    printf("Squares counted part 2: %d\n", foundSquaresCount);

}
#include <stdio.h>
#include <stdlib.h>

void freeGrid(int** grid , int n)
{
    for(int i = 0 ; i < n ; i++)
    {
        free(grid[i]);
        grid[i] = NULL;
    }
    free(grid);
}

int** createGrid(int n)
{
    int** grid = malloc(n * sizeof(int *));
    if(grid == NULL)
    {
        freeGrid(grid , n);
        return NULL;
    }

    for(int i = 0 ; i < n ; i++)
    {
        grid[i] = calloc(n , sizeof(int *));
        if(grid[i] == NULL)
        {
            freeGrid(grid , i);
            return NULL;
        }
    }

    return grid;
}

int countNeighbours(int** grid , int n , int r , int c)
{
    int total = 0;
    int lower[2] = {r-1 , c-1};
    int upper[2] = {r+1 , c+1};
    for(int i = 0 ; i < 2 ; i++)
    {
        if(lower[i] < 0)
        {
            lower[i] += 1;
        }
        if(upper[i] >= n)
        {
            upper[i] -= 1;
        }
    }
    for(int i = lower[0] ; i <= upper[0] ; i++)
    {
        for(int j = lower[1] ; j <= upper[1] ; j++)
        {
            if(i == r && j == c)
            {
                continue;
            }
            if(grid[i][j] == 1)
            {
                total += 1;
            }
        }
    }
    return total;
}

int main(int argc , char* argv[])
{
    int n;
    int g;
    int neighbours;
    int **temp;

    if(argc != 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];

    FILE* file = fopen(filename, "r");
    if(file == NULL)
    {
        printf("No file provided or provided file does not exist.\n");
        return 1;
    }

    if(fscanf(file , "%d", &n) != 1 || fscanf(file , "%d" , &g) != 1 || n <= 0)
    {
        printf("Invalid values.");
        return 1;
    }


    int** cGrid = createGrid(n);
    int** nGrid = createGrid(n);

    if(nGrid == NULL || cGrid == NULL)
    {
        if(cGrid != NULL)
        {
            freeGrid(cGrid , n);
        }

        if(nGrid != NULL)
        {
            freeGrid(nGrid , n);
        }

        printf("Could not allocate grids.");
        return 1;
    }

    for(int i = 0 ; i < n ; i++)
    {
        for(int j = 0 ; j < n ; j++)
        {
            if(fscanf(file , "%d" , &cGrid[i][j]) != 1)
            {
                freeGrid(cGrid , n);
                freeGrid(nGrid , n);
                printf("Invalid grid data");
                return 1;
            }
        }
    }

    for(int k = 0 ; k < g ; k++)
    {
        for(int i = 0 ; i < n ; i++)
        {
            for(int j = 0 ; j < n ; j++)
            {
                neighbours = countNeighbours(cGrid , n , i , j);
                if(cGrid[i][j] == 1)
                {
                    if(neighbours < 2 || neighbours > 3)
                    {
                        nGrid[i][j] = 0;
                    }
                    else
                    {
                        nGrid[i][j] = 1;
                    }
                }
                else if(cGrid[i][j] == 0)
                {
                    if(neighbours == 3)
                    {
                        nGrid[i][j] = 1;
                    }
                    else
                    {
                        nGrid[i][j] = 0;
                    }
                }
            }
        }
        temp = cGrid;
        cGrid = nGrid;
        nGrid = temp;
    }

    for(int i = 0 ; i < n ; i++)
    {
        for(int j = 0 ; j < n ; j++)
        {
            printf("%d " , cGrid[i][j]);
        }
        printf("\n");
    }

    freeGrid(nGrid , n);
    freeGrid(cGrid , n);

    nGrid = NULL;
    cGrid = NULL;

    fclose(file);

    return 0;
}
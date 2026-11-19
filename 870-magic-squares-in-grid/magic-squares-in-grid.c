int findrowsum(int **grid,int row,int col)
{
    int sum = 0;
    int visited[10];
    for(int i=0;i<10;i++)
    {
        visited[i] = 0;
    }

    for(int i=0;i<3;i++)
    {
        int rowsum = 0;
        for(int j=0;j<3;j++)
        {
            int val = grid[row+i][col+j];
            if(val < 1 || val > 9 || visited[val])
                return 0;

            visited[val] = 1;
            rowsum += val;
        }
        if(i==0)
        {
            sum = rowsum;
        }
        else if(sum != rowsum)
        {
             return 0;
        }
    }
    return 1;
}

int findcolsum(int **grid,int row,int col)
{
    int sum = 0;
    int visited[10];
    for(int i=0;i<10;i++)
    {
        visited[i] = 0;
    }

    for(int i=0;i<3;i++)
    {
        int colsum = 0;
        for(int j=0;j<3;j++)
        {
            int val = grid[row+j][col+i];
            if(val < 1 || val > 9 || visited[val])
                return 0;

            visited[val] = 1;
            colsum += val;
        }
        if(i==0)
        {
            sum = colsum;
        }
        else if(sum != colsum)
        {
             return 0;
        }
    }
    return 1;
}

int diagonalsum(int **grid,int row,int col)
{
    int diagonalsum1 = 0;
    int diagonalsum2 = 0;

    diagonalsum1 = grid[row][col] + grid[row+1][col+1] + grid[row+2][col+2];
    diagonalsum2 = grid[row][col+2] + grid[row+1][col+1] + grid[row+2][col];

    if(diagonalsum1 == diagonalsum2)
        return 1;
    else
        return 0;

    
}


int numMagicSquaresInside(int** grid, int gridSize, int* gridColSize) {
    int count  = 0;
    for(int i=0;i<gridSize-2;i++)
    {
        for(int j=0;j<gridColSize[0]-2;j++)
        {
            if(!findrowsum(grid,i,j))
                continue;
            if(!findcolsum(grid,i,j))
                continue;
            if(!diagonalsum(grid,i,j))
                continue;
            
            count++;

        }
    }
    return count;
}
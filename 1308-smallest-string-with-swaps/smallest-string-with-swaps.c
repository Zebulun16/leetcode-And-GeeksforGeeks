int find(int parent[], int x)
{
    if(parent[x] != x)
        parent[x] = find(parent, parent[x]);

    return parent[x];
}

void unite(int parent[], int size[], int a, int b)
{
    int rootA = find(parent, a);
    int rootB = find(parent, b);

    if(rootA == rootB)
        return;

    // Union by size
    if(size[rootA] < size[rootB])
    {
        int temp = rootA;
        rootA = rootB;
        rootB = temp;
    }

    parent[rootB] = rootA;
    size[rootA] += size[rootB];
}

char* smallestStringWithSwaps(
    char* s,
    int** pairs,
    int pairsSize,
    int* pairsColSize)
{
    int n = strlen(s);

    int* parent = (int*)malloc(n * sizeof(int));
    int* size = (int*)malloc(n * sizeof(int));

    // 26 character frequencies for every component
    int* freq = (int*)calloc((size_t)n * 26, sizeof(int));

    // Initialize DSU
    for(int i = 0; i < n; i++)
    {
        parent[i] = i;
        size[i] = 1;
    }

    // Connect indices
    for(int i = 0; i < pairsSize; i++)
    {
        unite(parent, size, pairs[i][0], pairs[i][1]);
    }

    // Count characters in each connected component
    for(int i = 0; i < n; i++)
    {
        int root = find(parent, i);
        freq[root * 26 + (s[i] - 'a')]++;
    }

    // Construct lexicographically smallest string
    for(int i = 0; i < n; i++)
    {
        int root = find(parent, i);

        for(int ch = 0; ch < 26; ch++)
        {
            int pos = root * 26 + ch;

            if(freq[pos] > 0)
            {
                s[i] = 'a' + ch;
                freq[pos]--;
                break;
            }
        }
    }

    free(parent);
    free(size);
    free(freq);

    return s;
}
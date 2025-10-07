#include <stdio.h>
#include <limits.h>
#define N 4   
int g[N][N];      
int bestCost = INT_MAX;
int bestPath[N + 1];
void swap(int *a, int *b) 
{ 
    int t = *a; 
    *a = *b; 
    *b = t; 
}

void evaluate_path(int start, int p[], int m) 
{
    int cost = 0, prev = start;
    for (int i = 0; i < m; i++) 
    {
        cost += g[prev][p[i]];
        prev = p[i];
    }
    cost += g[prev][start];  

    if (cost < bestCost) 
    {
        bestCost = cost;
        bestPath[0] = start;
        for (int i = 0; i < m; i++) bestPath[i + 1] = p[i];
        bestPath[m + 1] = start;
    }
}

void permute(int start, int arr[], int l, int r) 
{
    if (l == r) 
    {
        evaluate_path(start, arr, r + 1);
        return;
    }
    for (int i = l; i <= r; i++) 
    {
        swap(&arr[l], &arr[i]);
        permute(start, arr, l + 1, r);
        swap(&arr[l], &arr[i]);
    }
}

int main() {
    printf("----- TRAVELLING SALESMAN PROBLEM (TSP) -----\n");
    printf("Number of cities: %d\n", N);
    printf("Enter the distance matrix (use 0 for same city):\n\n");

    for (int i = 0; i < N; i++) 
    {
        for (int j = 0; j < N; j++) 
        {
            printf("Distance from city %d to city %d: ", i + 1, j + 1);
            scanf("%d", &g[i][j]);
        }
    }

    for (int start = 0; start < N; start++) 
    {
        int others[N - 1], k = 0;
        for (int c = 0; c < N; c++)
            if (c != start)
                others[k++] = c;
        permute(start, others, 0, N - 2);
    }

    printf("\n----- OUTPUT -----\n");
    printf("Shortest Path: ");
    for (int i = 0; i <= N; i++) 
    {
        printf("%d", bestPath[i] + 1);
        if (i < N) printf(" -> ");
    }
    printf("\nMinimum Cost of Travelling: %d\n", bestCost);

    return 0;
}

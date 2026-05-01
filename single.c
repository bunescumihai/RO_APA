#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1005

int n, m, steps;

static unsigned char grid[MAX][MAX];
static unsigned char newGrid[MAX][MAX];

int dx[] = {-1,-1,-1,0,0,1,1,1};
int dy[] = {-1,0,1,-1,1,-1,0,1};

// numără vecini
int countNeighbors(int x, int y) {
    int count = 0;

    for (int k = 0; k < 8; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];

        if (nx >= 0 && nx < n && ny >= 0 && ny < m)
            count += grid[nx][ny];
    }

    return count;
}

// un pas Game of Life
void step() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {

            int neighbors = countNeighbors(i, j);

            if (grid[i][j])
                newGrid[i][j] = (neighbors == 2 || neighbors == 3);
            else
                newGrid[i][j] = (neighbors == 3);
        }
    }

    // copiere în grid
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            grid[i][j] = newGrid[i][j];
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }
    

    FILE *fin = fopen(argv[1], "r");
    if (!fin) {
        printf("Error opening file\n");
        return 1;
    }

    // citire date
    fscanf(fin, "%d %d %d", &n, &m, &steps);

    int temp;

	for (int i = 0; i < n; i++) {
	    for (int j = 0; j < m; j++) {
		if (fscanf(fin, "%d", &temp) != 1) {
		    printf("Error reading at %d %d\n", i, j);
		    return 1;
		}
		grid[i][j] = (unsigned char)temp;
	    }
	}

    fclose(fin);

    // cronometrare
    clock_t start = clock();

    for (int s = 0; s < steps; s++)
        step();

    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("%.6f\n", time_taken);

    return 0;
}

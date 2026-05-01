#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define MAX 1005

unsigned char grid[MAX][MAX];
unsigned char local[MAX][MAX];
unsigned char next[MAX][MAX];

int n, m, steps;

int dx[] = {-1,-1,-1,0,0,1,1,1};
int dy[] = {-1,0,1,-1,1,-1,0,1};

/* timing */
double start_time, end_time;

int countNeighbors(int x, int y) {
    int c = 0;
    for (int k = 0; k < 8; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];
        if (nx >= 0 && nx < n && ny >= 0 && ny < m)
            c += local[nx][ny];
    }
    return c;
}

void stepLocal(int rows) {
    for (int i = 1; i <= rows; i++) {
        for (int j = 0; j < m; j++) {

            int nb = countNeighbors(i, j);

            if (local[i][j])
                next[i][j] = (nb == 2 || nb == 3);
            else
                next[i][j] = (nb == 3);
        }
    }

    for (int i = 1; i <= rows; i++)
        for (int j = 0; j < m; j++)
            local[i][j] = next[i][j];
}

int main(int argc, char *argv[]) {
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc < 2) {
        if (rank == 0)
            printf("Usage: %s input.txt\n", argv[0]);
        MPI_Finalize();
        return 1;
    }

    /* ================= ROOT citește fișier ================= */
    if (rank == 0) {
        FILE *f = fopen(argv[1], "r");
        if (!f) {
            printf("Error opening file\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        fscanf(f, "%d %d %d", &n, &m, &steps);

        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                int x;
                fscanf(f, "%d", &x);
                grid[i][j] = (unsigned char)x;
            }

        fclose(f);
    }

    /* broadcast dimensiuni */
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&m, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&steps, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int rows = n / size;

    /* ================= start timing ================= */
    MPI_Barrier(MPI_COMM_WORLD);
    start_time = MPI_Wtime();

    /* distribuire */
    MPI_Scatter(grid, rows * m, MPI_UNSIGNED_CHAR,
                local[1], rows * m, MPI_UNSIGNED_CHAR,
                0, MPI_COMM_WORLD);

    /* ================= simulare ================= */
    for (int s = 0; s < steps; s++) {

        if (rank > 0)
            MPI_Send(local[1], m, MPI_UNSIGNED_CHAR, rank - 1, 0, MPI_COMM_WORLD);

        if (rank < size - 1)
            MPI_Recv(local[rows + 1], m, MPI_UNSIGNED_CHAR, rank + 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        if (rank < size - 1)
            MPI_Send(local[rows], m, MPI_UNSIGNED_CHAR, rank + 1, 1, MPI_COMM_WORLD);

        if (rank > 0)
            MPI_Recv(local[0], m, MPI_UNSIGNED_CHAR, rank - 1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        stepLocal(rows);
    }

    /* colectare */
    MPI_Gather(local[1], rows * m, MPI_UNSIGNED_CHAR,
               grid, rows * m, MPI_UNSIGNED_CHAR,
               0, MPI_COMM_WORLD);

    /* ================= stop timing ================= */
    MPI_Barrier(MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    /* output */
    if (rank == 0) {
        printf("%.6f\n", end_time - start_time);
    }

    MPI_Finalize();
    return 0;
}

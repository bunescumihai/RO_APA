#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Folosire: %s <randuri> <coloane> <iteratii> <fisier_iesire>\n", argv[0]);
        printf("Exemplu: %s 50 50 100 matrice.txt\n", argv[0]);
        return 1;
    }
    
    int rows = atoi(argv[1]);
    int cols = atoi(argv[2]);
    int iter = atoi(argv[3]);
    char *filename = argv[4];
    
    if (rows <= 0 || cols <= 0 || iter <= 0) {
        printf("Eroare: toate numerele trebuie sa fie > 0\n");
        return 1;
    }
    
    srand(time(NULL));
    
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Eroare: nu pot deschide fisierul %s\n", filename);
        return 1;
    }
    
    // Scrie: randuri coloane iteratii
    fprintf(f, "%d %d %d\n", rows, cols, iter);
    
    // Generează matricea random (0 = mort, 1 = viu)
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int val = rand() % 2;
            fprintf(f, "%d ", val);
        }
        fprintf(f, "\n");
    }
    
    fclose(f);
    
    printf("Generat: %s (%d x %d, %d iteratii)\n", filename, rows, cols, iter);
    return 0;
}

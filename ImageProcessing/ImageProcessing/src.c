#include "IOfun.h"
#include "ImgFun.h"

int main(int argc, char* argv[]) {
    FILE* fin_d, * fin_k, * fout;
    struct dati d, kernel, res_finale;
    //clock_t start, stop;
    double start, stop;
    double tempo;
    int i;

    if (argv[1] == NULL || argv[2] == NULL || argv[3] == NULL) {
        printf("Numero di parametri errato! Mi aspetto 3 parametri (img.txt kernel.txt result.txt)\n");
        exit(1);
    }

    if (!(fin_d = fopen(argv[1], "r")))
    {
        perror("Error");
        exit(1);
    }

    if (!(fin_k = fopen(argv[2], "r")))
    {
        perror("Error");
        exit(1);
    }

    if (!(fout = fopen(argv[3], "w")))
    {
        perror("Error");
        exit(1);
    }

    loadFile(fin_d, &d);
    loadFile(fin_k, &kernel);

    res_finale.righe = d.righe;
    res_finale.colonne = d.colonne;
	// allochiamo la memoria per la matrice che conterrà il risultato finale
    res_finale.data = (int*)malloc((res_finale.righe * res_finale.colonne) * sizeof(int));

    // parallelizziamo mediante le libreria OpenMP l'inizializzazione a 0 della matrice che conterrà il risultato finale
# pragma omp parallel for private(i) shared(res_finale)
    for (i = 0; i < res_finale.righe * res_finale.colonne; i++) {
        res_finale.data[i] = 0;
    }

    start = omp_get_wtime();
    //start = clock();
    imageProcessing(&d, &kernel, &res_finale);
    stop = omp_get_wtime();
    //stop = clock();
    tempo = stop - start;
    //tempo = ((double)(stop - start)) / CLOCKS_PER_SEC;
    printf("%lf", tempo);
    
	// richiamiamo la funzione che scriverà su file la matrice che conterrà il risultato finale
    writeFile(fout, &res_finale);

    fclose(fin_d);
    fclose(fin_k);
    fclose(fout);
    free(d.data);
    free(kernel.data);;
    free(res_finale.data);
    return 0;
}
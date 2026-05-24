#include "ImgFun.h"

// funzione che aggiunge una cornice di 0 di larghezza 2 affinché successivamente la convoluzione possa venir applicata a tutti gli elementi dell'immagine
void addFrame(struct dati* d, struct dati* res) {
	int count = 0;
	int i, j;
	for (i = 0; i < res->righe; i++) {
		for (j = 0; j < res->colonne; j++) {
			if (!(i == 0 || j == 0 || i == res->righe - 1 || j == res->colonne - 1 || i == 1 || j == 1 || i == res->righe - 2 || j == res->colonne - 2)) {
				res->data[i * res->colonne + j] = d->data[count];
				count++;
			}
		}
	}
}

// funzione che elimina la cornice esterna di larghezza 1 che non contiene informazione dell'immagine, ma che è stato il frutto della convoluzione dei pixel più esterni contenenti anche la cornice di 0
void deleteFrame(struct dati* d, struct dati* res) {
	int count = 0;
	int i, j;
	for (i = 0; i < d->righe; i++) {
		for (j = 0; j < d->colonne; j++) {
			if (!(i == 0 || j == 0 || i == d->righe - 1 || j == d->colonne - 1)) {
				res->data[count] = d->data[i * d->colonne + j];
				count++;
			}
		}
	}
}

// funzionne che effettivamente esegue la convoluzione tra l'immagine e il kernel, entrambi passati come parametro per riferimento
void convoluzione(struct dati* img, struct dati* kernel, struct dati* res)
{
	int i, j, k, z;
# pragma omp parallel for private(i, j, k, z) shared(img, kernel, res)
	for (i = 0; i < img->righe - 2; i++) {
		for (j = 0; j < img->colonne - 2; j++) {
			int risultato = 0;

			for (k = 0; k < kernel->righe; k++) {
				for (z = 0; z < kernel->colonne; z++) {
					risultato = risultato + img->data [(i + k) * img->colonne + (j + z)] * kernel->data[k * kernel->colonne + z];
				}
			}

			res->data[i * res->colonne + j] = risultato;
		}
	}
}

// funzione che richiama tutte le precedenti funzioni per memorizzare il risultato finale nella variabile passata come parametro per riferimento res_finale
void imageProcessing(struct dati* img, struct dati* kernel, struct dati* res_finale) {
    
    struct dati res_pre, res_k, res_post;
	int i;
    
    res_pre.righe = img->righe + 4;
    res_pre.colonne = img->colonne + 4;
	// allochiamo la memoria per la matrice che conterrà il risultato dopo la chiamata alla funzione addFrame
    res_pre.data = (int*)malloc((res_pre.righe * res_pre.colonne) * sizeof(int));
	
	// parallelizziamo mediante le libreria OpenMP l'inizializzazione a 0 della matrice che conterrà il risultato dopo la chiamata della funzione addFrame
# pragma omp parallel for private(i) shared(res_pre)
    for (i = 0; i < res_pre.righe * res_pre.colonne; i++) {
        res_pre.data[i] = 0;
    }

    res_k.righe = res_pre.righe - 2;
    res_k.colonne = res_pre.colonne - 2;
	// allochiamo la memoria per la matrice che conterrà il risultato dopo la chiamata alla funzione convoluzione
    res_k.data = (int*)malloc((res_k.righe * res_k.colonne) * sizeof(int));
	
	// parallelizziamo mediante le libreria OpenMP l'inizializzazione a 0 della matrice che conterrà il risultato dopo la chiamata della funzione convoluzione
# pragma omp parallel for private(i) shared(res_k)
    for (i = 0; i < res_k.righe * res_k.colonne; i++) {
        res_k.data[i] = 0;
    }

	// richiamiamo la funzione addFrame
    addFrame(img, &res_pre);
    //printValues(&res_pre);
	// richimiamo la funzione convoluzione
    convoluzione(&res_pre, kernel, &res_k);
    //printValues(&res_kx);
	// richiamiamo la funzione deleteFrame
    deleteFrame(&res_k, res_finale);
	
	// liberiamo la memoria allocata per le matrici
    free(res_pre.data);
    free(res_k.data);

}
#include "IOfun.h"

// funzione che salva nella struct dati d il contenuto del file puntato da fin
void loadFile(FILE* fin, struct dati* d) {

	fscanf(fin, "%d", &d->righe);
	fscanf(fin, "%d", &d->colonne);

	d->data = (int*)malloc((d->righe * d->colonne) * sizeof(int));

	if (d->data == NULL)
		exit(1);

	for (int i = 0; i < d->righe * d->colonne; i++) {
		fscanf(fin, "%d", &d->data[i]);
	}
}

// funzione che scrive nel file puntato da fout i dati contenuto nella struct dati d
void writeFile(FILE* fout, struct dati* d) {

	if (d->data == NULL)
		exit(1);

	fprintf(fout, "%d\t", d->righe);
	fprintf(fout, "%d\n", d->colonne);

	for (int i = 0; i < d->righe * d->colonne; i++) {
		if (i != 0 && i % d->colonne == 0)
			fprintf(fout, "\n");
		fprintf(fout, "%d\t", d->data[i]);
	}
	fprintf(fout, "\n");

}

// funzione che stampa la matrice contenuta nella struct dati d con una formattazione più chiara
void printValues(struct dati* d) {

	printf("%d\t", d->righe);
	printf("%d\n", d->colonne);

	for (int i = 0; i < d->righe * d->colonne; i++) {
		if (i != 0 && i % d->colonne == 0)
			printf("\n");
		printf("%d\t", d->data[i]);
	}
	printf("\n");
}
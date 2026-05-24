#include "myStructStd.h"

void addFrame(struct dati* d, struct dati* res);
void deleteFrame(struct dati* d, struct dati* res);
void convoluzione(struct dati* img, struct dati* kernel, struct dati* res);
void imageProcessing(struct dati* img, struct dati* kernel, struct dati* res_finale);
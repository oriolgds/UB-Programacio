/* Aquesta funció resol un sistema triangular superior per substitució enrere
 * Autor: Oriol Giner Díaz
 */
void substitucio(double **matU, double *c, int n){
    int i, j; double k;
    c[n] = c[n] / matU[n][n];
    for(i = n - 1; i>0; i--){
        k = 0;
        for(j = i + 1; j < n; j++){
            k += matU[i][j]*c[j];
        }
        c[i] = (c[i] - k) / matU[i][i];
    }
}
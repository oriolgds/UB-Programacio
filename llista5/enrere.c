/* Aquesta funció resol un sistema triangular superior per substitució enrere
 * Autor: Oriol Giner Díaz
 */
void substitucio(double **matU, double *c, int n){
    int i, j; double k;
    c[n - 1] = c[n - 1] / matU[n - 1][n - 1];
    for(i = n - 2; i>=0; i--){
        k = 0;
        for(j = i + 1; j <= n; j++){
            k += matU[i][j]*c[j];
        }
        c[i] = (c[i] - k) / matU[i][i];
    }
}
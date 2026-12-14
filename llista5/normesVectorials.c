/* Aquest programa calcula les tres normes d'un vector
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
void tres_normes(float *v, int *n);
int main(){
	int n, i=0; float *v;
	printf("Introdueix la dimensió del vector: ");
	if(scanf(" %d", &n) != 1 && n < 1) return 1;
	v = (float *)malloc(n * sizeof(float));
	/* Llegir els valors del vector */
	while(scanf(" %f", &v[i]) == 1 && i<n-1){
		i++;
	}
	/* Calcular les tres normes i mostrar-les per pantalla */
	tres_normes(v, &n);
	/* Alliberar memòria */
	free(v);
	return 0;
}
void tres_normes(float *v, int *n){
	int i; float *normes;
	normes = (float *)malloc(3 * sizeof(float));
	/* Inicialitzar les normes a 0 */
	for(i = 0; i<3; i++){
		normes[i]=0;
	}
	/* Calcular les tres normes al mateix bucle */
	for(i = 0; i<*n; i++){
		normes[0]+=fabs(v[i]);
		normes[1]+=v[i]*v[i];
		if(normes[2]<v[i]) normes[2] = v[i];
	}
	for(i = 0; i<3; i++){
		printf("Norma %d = %f\n", i+1, normes[i]);
	}
	free(normes);
	return;
}

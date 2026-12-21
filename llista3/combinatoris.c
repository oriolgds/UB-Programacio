/* Aquest programa calcula un nombre combinatori amb funcions recursives
 (m, n) = m!/(n!*(m-n)!)
 * Autor : Oriol Giner Díaz
 */

#include<stdio.h>
long int combinatori(int m, int n);
long int factorial(long n);

int main(void){
	int m, n;
	printf("Introdueix el teu nombre combinatori ¢(m, n) a calcular: ");
	if(scanf(" %d %d", &m, &n)!=2 || n>m || n<0 || m<0) return 1;
	printf("Resultat: %ld\n", combinatori(m, n));
	return 0;
}

long int combinatori(int m, int n){
	if(n > m - n){
		n = m - n;
	}
	return factorial(m)/(factorial(n)*factorial(m-n));
}

long int factorial(long int n){
	if(n<=1) return 1;
	return n*factorial(n-1);
}




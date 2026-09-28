/* Un programa simple per jugar al Kiriki
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
int main(void){
	/* Dos variables que seran els nombres pseudoaleatoris
	   El bucle repeteix el procediment pel segon jugador
	*/
	int i;
	srand(time(0));
	for(i=1; i<=10; i++){
		int a, b;
		printf("Torn del jugador %d:\n", i);
		a = rand()%6 + 1;
		b = rand()%6 + 1;
		if(a+b==3){
			printf("Has tret un Kiriki, la teva puntuació és de 50 punts!!!");
		} else if(a==b) {
			printf("Has tret una parella, la teva puntuació és de %d punts", a+b+20);
		}
		else {
			printf("La teva puntuació és de %d punts", a+b);
		}
		printf("\n\n");
	}
	return 0;
}

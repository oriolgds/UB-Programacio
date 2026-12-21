/* Llegeix un enter no nul i compta quants dígits són un 3 
 * Autor: Oriol Giner Díaz */
#include<stdio.h>

int main(void){
	int m, q;
	q = 0;	
	printf("Introdueix un nombre enter no null: ");
	scanf("%d", &m);
	while(m>0){
		if(m%10==3) q++;
		m = m/10;
	}

	
	printf("\nHi ha %d digits que són un 3\n", q);
	return 0;
}

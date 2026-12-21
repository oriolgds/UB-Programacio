/* Aquesta funció comprova si un caràcter és vocal o no
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>

int esVocal(char a){
	int i;
	char vocal[11] = "aeiouAEIOU";
	for(i=0; i != '\0'; i++){
		if(a==vocal[i]) return 1;
	}
	return 0;
}

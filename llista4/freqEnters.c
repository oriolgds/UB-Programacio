/* Autor: Oriol Giner Díaz
 * Aquest programa calcula la freqüència d'enters
 */
#include<stdio.h>

int main(){
	int freq[11];
	int n, i;
	for(i = 0; i<10; i++){
		freq[i] = 0;
	}
	while(scanf("%d", &n) == 1 && n >=0 && n<=10){
		freq[n] += 1;
	}
	printf("%6s|%-6s\n","X","freq(x)");
	for(i = 0; i<10; i++){
		printf("%6d|%6d\n", i, freq[i]);
	}
	return 0;
}

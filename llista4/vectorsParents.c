/* Aquest programa calcula els divisors d'un nombre
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>

int main(void){
    unsigned v[33], n, i;
    while(scanf("%u", &n) != 1 && n>=2 && n<=1000){
        printf("Ha de ser un nombre enter entre 2 i 1000");
    }
    /* Comprovar els divisor desde 1 fins a n */
    for(i = 1; i<=n; i++){
        if(n%i == 0){
            v[v[0]] = i;
            v[0]++;
        }
    }






    return 0;
}

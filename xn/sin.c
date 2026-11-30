#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#define H 16
#define N 200
#define EPOCHS 50000
#define LR 0.05
#define PI 3.14159265358979323846
int main(){
    double *W1, *W2, *a, *b1, *dW1, *db1, *dW2, db2 = 0.0, b2 = 0.0, *X, *Y;
    int i, j, epoch;
    double loss, z, y_hat, diff, d_out, d_z;
    char filepath[64];
    FILE *f;

    W1 = (double *)malloc(H * sizeof(double));
    W2 = (double *)malloc(H * sizeof(double));
    a = (double *)calloc(H, sizeof(double));
    b1 = (double *)calloc(H, sizeof(double));    
    dW1 = (double *)calloc(H, sizeof(double));
    dW2 = (double *)calloc(H, sizeof(double));    
    db1 = (double *)calloc(H, sizeof(double));

    srand(time(NULL));
    /* Assignar a W1 i W2 valors aleatoris a l'interval [-0.5, 0.5] */
    for(j = 0; j < H; j++){
        W1[j] = ((double) rand()/RAND_MAX) - 0.5;
        W2[j] = ((double) rand()/RAND_MAX) - 0.5;
    }

    /* Dataset d'entrenament */
    X = (double *)malloc(N * sizeof(double));
    Y = (double *)malloc(N * sizeof(double));
    for(i = 0; i < N; i++){
        X[i] = -PI + i*2*PI/(N-1);
        Y[i] = sin(X[i]);
    }

    /* Bucle d'entrenament */
    for(epoch = 0; epoch < EPOCHS; epoch++){
        /* Fase 1: Inicialitzar variables a 0 */
        loss = 0.0; db2 = 0.0;
        for(j = 0; j < H; j++){            
            dW1[j] = 0.0; dW2[j] = 0.0; db1[j] = 0.0; /* Posar a 0 taules de gradients */
        }

        /* Fase 2: Forward i Backward pass per cada mostra */
        for(i = 0; i < N; i++){
            /* Forward pass */
            y_hat = b2;
            for(j = 0; j < H; j++){
                z = W1[j] * X[i] + b1[j];
                a[j] = tanh(z);
                y_hat += W2[j] * a[j];
            }

            /* Calcul de l'error i retropropagacio */
            diff = y_hat - Y[i];
            loss += diff * diff;
            d_out = 2.0 * diff;
            db2 += d_out;

            for(j = 0; j < H; j++){
                dW2[j] += d_out * a[j];
                d_z = d_out * W2[j] * (1.0 - a[j] * a[j]);
                dW1[j] += d_z * X[i];
                db1[j] += d_z;
            }
        }

        /* Fase 3: Actualitzacio de pesos (Descens de gradient) */
        b2 -= LR * (db2 / N);
        for(j = 0; j < H; j++){
            W1[j] -= LR * (dW1[j] / N);
            b1[j] -= LR * (db1[j] / N);
            W2[j] -= LR * (dW2[j] / N);
        }

        /* Mostrar progres cada 500 epoques */
        if(epoch % 500 == 0){
            printf("Epoca %d - MSE: %.6f\n", epoch, loss / N);
        }
    }
    printf("Epoca %d - MSE final: %.6f\n", EPOCHS, loss / N);

    /* Exportar resultats a CSV */
    snprintf(filepath, sizeof(filepath), "./%d/%d.csv", H, epoch);
    f = fopen(filepath, "w");
    if(f == NULL){
        printf("Error en crear l'arxiu CSV\n");
        free(W1); free(W2); free(b1); free(a); free(dW1); free(dW2); free(db1); free(X); free(Y);
        return 1;
    }
    fprintf(f, "x,real,prediccion\n");
    for(i = 0; i < N; i++){
        y_hat = b2;
        for(j = 0; j < H; j++){
            z = W1[j] * X[i] + b1[j];
            a[j] = tanh(z);
            y_hat += W2[j] * a[j];
        }
        fprintf(f, "%.6f,%.6f,%.6f\n", X[i], Y[i], y_hat);
    }
    fclose(f);

    free(W1); free(W2); free(b1); free(a); free(dW1); free(dW2); free(db1); free(X); free(Y);
    return 0;
}
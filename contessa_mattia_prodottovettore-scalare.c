/*ES2  (PRODOTTO DI UN VETTORE PER UNO SCALARE) Creare un programma in linguaggio C che carichi
da input un vettore a di N interi (N inserito da tastiera) e riempia un secondo vettore b di tipo opportuno
e di medesima dimensione con il prodotto di a per il numero reale num caricato da input.
(Il prodotto va fatto per ciascun elemento). Visualizzare il vettore b a video. */
#include <stdlib.h>
#include <stdio.h>
main()

{
    int n,i; //variabili per la grandezza del vettore e indice
    float num; //numero che moltiplica

    printf("Digitare la quantita' di numeri da inserire:   ");
    scanf("%d",&n);
    while (n<=0)
    {
        printf("\n\nERRORE! Il numero non puo' essere minore di 1.\n\n");
        printf("Reinserire:   ");
        scanf("%d",&n);
    }
    float vettoreinput[n], vettoreoutput[n]; //dichiarazione vettori

    for (i=0;i<n;i++) //ciclo per inserimento degli elementi dei vettori
    {
        printf("\nInserire il %d' numero:  ",i+1);
        scanf("%f",&vettoreinput[i]);
    }

    printf("\nInserire il numero moltiplicatore:  ");
    scanf("%f",&num);

    for (i=0;i<n;i++)  //ciclo per la moltiplicazione del vettore e dello scalare
    {
        vettoreoutput[i]=vettoreinput[i]*num;
        printf("\n\nIl risultato della moltiplicazione tra %.3f e %.3f da come risultato: %.3f",vettoreinput[i], num, vettoreoutput[i]);
    }

}

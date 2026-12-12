/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma permette di inserire da tastiera un numero N di interi.
 * Gli interi vengono memorizzati nel primo vettore e moltiplicati, uno alla
 * volta, per un numero reale scelto dall'utente. I risultati vengono salvati
 * in un secondo vettore della stessa dimensione e visualizzati a video.
 *
 * L'esercizio usa un vettore come area di memoria contigua: ogni elemento ha
 * una posizione identificata da un indice. Il primo elemento si trova alla
 * posizione zero; l'ultimo elemento si trova alla posizione N-1.
 */

#include <stdlib.h>
#include <stdio.h>

int main(void)
{
    /* n contiene il numero di elementi, i è l'indice dei cicli. */
    int n;
    int i;

    /* num è un numero reale e può quindi contenere una parte decimale. */
    float num;

    /* Richiesta della dimensione del vettore. */
    printf("Digitare la quantita' di numeri da inserire:   ");
    scanf("%d", &n);

    /* La dimensione deve essere positiva. */
    while (n <= 0)
    {
        printf("\n\nERRORE! Il numero non puo' essere minore di 1.\n\n");
        printf("Reinserire:   ");
        scanf("%d", &n);
    }

    /*
     * vettoreinput conserva gli interi inseriti dall'utente.
     * vettoreoutput conserva i risultati in virgola mobile.
     * Entrambi hanno dimensione N, quindi occupano posizioni da 0 a n-1.
     */
    int vettoreinput[n];
    float vettoreoutput[n];

    /* Inserimento degli elementi nel primo vettore. */
    for (i = 0; i < n; i++)
    {
        printf("\nInserire il %d' numero:  ", i + 1);
        scanf("%d", &vettoreinput[i]);
    }

    /* Richiesta dello scalare reale con cui moltiplicare gli elementi. */
    printf("\nInserire il numero moltiplicatore:  ");
    scanf("%f", &num);

    /* Moltiplicazione di ogni elemento e visualizzazione del risultato. */
    for (i = 0; i < n; i++)
    {
        vettoreoutput[i] = vettoreinput[i] * num;
        printf("\n\nIl risultato della moltiplicazione tra %d e %.3f da come risultato: %.3f",
               vettoreinput[i], num, vettoreoutput[i]);
    }

    printf("\n\n\n");
    system("PAUSE");

    /* Indica al sistema operativo che il programma è terminato correttamente. */
    return 0;
}

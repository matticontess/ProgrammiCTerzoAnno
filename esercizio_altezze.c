/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma memorizza le altezze di un gruppo di studenti. Dal menu si
 * possono visualizzare tutte le altezze oppure trovare il numero dello
 * studente più alto. Il numero dello studente corrisponde alla posizione
 * nell'elenco, a partire da 1.
 *
 * Le altezze sono conservate in un array: ogni elemento contiene l'altezza
 * di uno studente. Il programma cerca il valore massimo controllando gli
 * elementi dell'array, senza leggere oltre la fine dell'elenco.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    int nstud;
    int i;
    int scelta;

    /* Chiede un numero di studenti almeno pari a 2. */
    printf("Inserire il numero di studenti: ");
    if (scanf("%d", &nstud) != 1)
    {
        printf("Input non valido.\n");
        return 1;
    }

    while (nstud < 2)
    {
        printf("ERRORE! Il numero deve essere almeno 2.\nReinserire: ");
        if (scanf("%d", &nstud) != 1)
        {
            printf("Input non valido.\n");
            return 1;
        }
    }

    /* Crea un array con un elemento per ogni studente. */
    int reg[nstud];
    for (i = 0; i < nstud; i++)
    {
        printf("Inserire l'altezza dello studente n. %d: ", i + 1);
        if (scanf("%d", &reg[i]) != 1)
        {
            printf("Altezza non valida.\n");
            return 1;
        }
    }

    /* Mostra le operazioni disponibili e legge la scelta. */
    printf("\nMenu' di scelta:\n");
    printf("1. Stampa di tutte le altezze\n");
    printf("2. Stampa il numero dello studente piu' alto\n");
    printf("3. Uscita\n");
    printf("Digitare il numero corrispondente alla scelta: ");
    if (scanf("%d", &scelta) != 1)
    {
        printf("Scelta non valida.\n");
        return 1;
    }

    switch (scelta)
    {
    case 1:
        /* Stampa ogni altezza insieme al numero dello studente. */
        for (i = 0; i < nstud; i++)
        {
            printf("Studente n. %d: %d\n", i + 1, reg[i]);
        }
        break;

    case 2:
    {
        /* L'indice 0 è inizialmente il più alto conosciuto. */
        int indiceMassimo = 0;

        /* Confronta gli altri valori e conserva l'indice del massimo. */
        for (i = 1; i < nstud; i++)
        {
            if (reg[i] > reg[indiceMassimo])
            {
                indiceMassimo = i;
            }
        }

        printf("Lo studente piu' alto e' il n. %d (altezza: %d).\n",
               indiceMassimo + 1, reg[indiceMassimo]);
        break;
    }

    case 3:
        printf("Uscita dal programma effettuata.\n");
        break;

    default:
        printf("Scelta non valida.\n");
        break;
    }
    system("PAUSE");
    return 0;
}

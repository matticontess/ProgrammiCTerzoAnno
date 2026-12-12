#include <stdio.h>
main()
{
    int i, nstud;
    char scelta;
    printf("Inserire il numero di studenti:  ");
    scanf("%d", &nstud);
    while (nstud<=2)
    {
        printf("ERRORE! Il numero non puo' essere minore di 2.\nReinserire:  ");
        scanf("%d", &nstud);
    }
    int reg[nstud];
    for (i=0;i<nstud;i++)
    {
        printf("Inserire l'altezza del %d' studente:  ",i+1);
        scanf("%d",&reg[i]);
    }
    fflush(stdin);
    system ("cls");
    printf("Menu' di scelta:\n");
    printf("1. Stampa di tutte le altezze\n");
    printf("2. Strampa numero registro dello studente piu' alto\n");
    printf("3. Uscita");
    printf("\n\nDigitare il numero corrispondente alla scelta:  ");
    fflush(stdin);
    scelta=getchar();
    switch (scelta)
    {
    case '1':
        for (i=0;i<nstud;i++)
        {
            printf("\nStudente n. %d : %d",i+1, reg[i]);
        }
        break;
    case '2':
        for (i=0;i<nstud; i++)
        {
            if (reg[i]>reg[i+1])
            {
                break;
            }
        }
        printf("\nLo studente piu' alto e': n.%d\n",i+1);
    break;
    case '3':
        printf("\n\nUscita dal programma effettuata.");
        return;

    }
    system ("PAUSE");

}

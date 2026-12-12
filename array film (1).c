/*
 * I commenti presenti in questo documento sono sviluppati dall'IA.
 * @author Mattia Contessa
 * @organization IIS "Marco Polo" - Colico (LC)
 *
 * SCOPO DEL PROGRAMMA
 * Il programma gestisce un archivio di film memorizzato in un vettore.
 * Per ogni film registra identificativo, titolo, regista, genere, anno,
 * durata, rating e presenza dei sottotitoli. Il menu consente di inserire
 * nuovi film, visualizzare l'intero archivio, cercare film in base a diversi
 * campi e mostrare quelli con rating minimo o massimo.
 *
 * I film sono salvati in un array di strutture: ogni elemento raggruppa i
 * dati relativi a un singolo film e l'indice dell'array permette di accedervi.
 * La variabile cont indica quanti elementi sono stati effettivamente inseriti,
 * così le operazioni lavorano solo sui dati validi e non sull'intero array.
 * L'archivio è mantenuto in memoria durante l'esecuzione e non viene salvato
 * su file; al termine del programma i dati inseriti vengono quindi persi.
 */
/*
Si desidera caricare da input i dati di 3 film (usare un vettore)
di cui occorre registrare le seguenti informazioni:
- id
- titolo
- regista (nome e cognome)
- genere
- anno
- durata
- rating ( da 1 a 5)
- sottotitolato (s/n)
Caricare inizialmente da input i dati dei 2 film e successivamentea
chiedere di quale film si desidera visualizzare i dati (richiedere l'id).
Visualizzare poi i dati del film di durata massima e di quelli con rating
inserito dall'utente.
--------
A partire dal file array film.c caricato su Teams
Caricare da input i dati di 3 film (usare un vettore)
Proporre un menu che permetta:
1.INSERIMENTO NUOVO FILM
 2.LISTA COMPLETA FILM
 3.RICERCA FILM PER TITOLO
 4:VISUALIZZA FILM CON RATING MINIMO
 5.USCITA
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 1000

static void svuotaInput(void)
{
    int c;
    /* Consuma i caratteri rimasti nella riga corrente, fino a Invio o EOF. */
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* fflush(stdin) non è standard C: elimina i caratteri residui fino all'invio. */
#define fflush(stream) svuotaInput()

int main(void)
{
        /* Struttura che definisce i campi memorizzati per ciascun film.
             L'array f contiene al massimo MAX strutture di questo tipo. */
    struct recFilm{     // dichiarazione tipo struct
      unsigned id :3;
      char titolo[30];
      char regista[80];
      char genere[15];
      unsigned anno;
      unsigned durata;
      unsigned rating;
      unsigned sott;
    } f[MAX];
    int cont=0; // Numero di film validi attualmente presenti in f.
    int n,i; //n per chiedere id dei film e i contatore per for
    char strinp[80];
    int max,min;
    while(1)
    {
        /* Il menu principale viene riproposto dopo ogni operazione, finché
           l'utente non sceglie l'uscita. */
        fflush(stdin);
        system("cls");
        printf("******MENU DI SCELTA******");
        printf("\n 1 - INSERIMENTO NUOVO FILM ");
        printf("\n 2 - LISTA COMPLETA FILM");
        printf("\n 3 - RICERCA FILM PER ID,TITOLO,REGISTA,GENERE,ANNO,DURATA O RATING");
        printf("\n 4 - VISUALIZZA FILM CON RATING MINIMO O MASSIMO");
        printf("\n 5 - USCITA");
        printf("\nDigitare il numero corrispondente alla scelta:  ");
        char scelta;
        scelta=getchar();
        while (scelta!='1'&&scelta!='2'&&scelta!='3'&&scelta!='4'&&scelta!='5')
        {
            fflush(stdin);
            printf("\nERRORE! Scelta non valida.\n");
            printf("Reinserire:  ");
            scelta=getchar();
        }
        switch (scelta)
        {
        case '1':
            /* Inserisce i film nelle prime posizioni libere dell'array.
               Dopo il primo inserimento, l'utente può interrompere o continuare. */
            for(i=0;i<MAX;i++)
            {
                if(i!=0)
                {
                    fflush(stdin);
                    printf("\nSi vuole continuare a inserire film?\n(1 - si  0 - no)\nDigitare: ");
                    scelta=getchar();
                    while(scelta!='0'&&scelta!='1')
                    {
                        fflush(stdin);
                        printf("ERRORE! La scelta deve essere compresa tra 0 e 1.\nReinserire:  ");
                        scelta=getchar();
                    }
                    if(scelta=='0')
                        break;
                }
                system("cls");
                printf("\n***DATI DEL %d' FILM***\n", i+1);
                f[i].id=i+1;
                fflush(stdin);
                printf("\nTitolo: ");
                gets(f[i].titolo);
                printf("\nRegista (COGNOME e NOME): ");
                gets(f[i].regista);
                printf("\nGenere: ");
                gets(f[i].genere);
                printf("\nAnno uscita: ");
                scanf("%d",&f[i].anno);
                while(f[i].anno<=1900 || f[i].anno>2025)
                {
                    printf("Anno non valido! \n");
                    printf("\nAnno uscita: ");
                    scanf("%d",&f[i].anno);
                }
                printf("\nDurata: ");
                scanf("%d",&f[i].durata);
                while(f[i].durata<0 || f[i].durata>511)
                {
                    printf("Durata non valida! \n");
                    printf("\nDurata: ");
                    scanf("%d",&f[i].durata);
                }
                printf("\nRating: ");
                scanf("%d",&f[i].rating);
                while(f[i].rating<1 || f[i].rating>5)
                {
                    printf("Esprimere un rating da 1 a 5! \n");
                    printf("\nRating: ");
                    scanf("%d",&f[i].rating);
                }
                printf("\nFilm sottotitolato? \n(0 - si'\n1 - no) : ");
                scanf("%d",&f[i].sott);
                while(f[i].sott!=1 && f[i].sott!=0)
                {
                    printf("Inserire 0 o 1! \n");
                    printf("\nFilm sottotitolato? \n(0 - si'\n1 - no) : ");
                    scanf("%d",&f[i].sott);
                }
                cont++;
            }
        break;
        case '2':
            /* Scorre soltanto le cont posizioni compilate e stampa tutti i
               campi di ciascun film registrato. */
            system("cls");
            printf("******LISTA COMPLETA FILM******\n\n");
            if(cont==0)
            {
                printf("Lista film vuota.\n\n\n");
                system("PAUSE");
            }
            else
            {
                for(i=0;i<cont;i++)
                 {
                    printf("Film n.%d:\n",i+1);
                    printf("Id: %d\n", f[i].id);
                    printf("Titolo: %s\n", f[i].titolo);
                    printf("Regista: %s\n", f[i].regista);
                    printf("Genere: %s\n", f[i].genere);
                    printf("Anno: %d\n", f[i].anno);
                    printf("Durata: %d\n", f[i].durata);
                    printf("Rating: %d\n", f[i].rating);
                    if(f[i].id==0)
                        printf("Sottotitolato: si'\n");
                    else
                        printf("Sottotitolato: no\n");

                    printf("\n\n\n");
                 }
                 system ("PAUSE");
            }
        break;
        case '3':
            /* La ricerca non ha senso se l'archivio è vuoto. In caso contrario
               viene chiesto il campo da usare come criterio di confronto. */
            if(cont==0)
            {
                printf("\nLista film vuota, impossibile effettuare la ricerca.\n\n\n");
                system("pause");
            }
            else
            {
                printf("\n\n******MENU DI SCELTA******\n");
                printf("1 - Ricerca film per ID\n");
                printf("2 - Ricerca film per titolo\n");
                printf("3 - Ricerca film per regista\n");
                printf("4 - Ricerca film per genere\n");
                printf("5 - Ricerca film per anno\n");
                printf("6 - Ricerca film per durata\n");
                printf("7 - Ricerca film per rating\n");
                fflush(stdin);
                printf("Digitare il numero corrispondente alla scelta:  ");
                scelta=getchar();
                while (scelta!='1'&&scelta!='2'&&scelta!='3'&&scelta!='4'&&scelta!='5'&&scelta!='6'&&scelta!='7')
                {
                    fflush(stdin);
                    printf("\nERRORE! La scelta deve essere compresa tra 1 e 7.\nReinserire:  ");
                    scelta=getchar();
                }
                switch(scelta)
                {
                case '1':
                    /* L'ID coincide con la posizione del film più uno; dopo
                       averlo validato, si accede direttamente all'elemento. */
                    system("cls");
                    printf("******RICERCA FILM PER ID******\n\n");
                    printf("Digitare l'ID del film:  ");
                    scanf("%d",&n);
                    while (n<1 || n>cont+1)
                    {
                        printf("ERRORE! L'ID deve essere compreso tra 1 e %d",cont);
                        printf("\nReinserire:  ");
                        scanf("%d",&n);
                    }
                    for(i=0;i<cont;i++)
                    {
                        printf("Id:%d\n", f[n-1].id);
                        printf("Titolo:%s\n", f[n-1].titolo);
                        printf("Regista:%s\n", f[n-1].regista);
                        printf("Genere:%s\n", f[n-1].genere);
                        printf("Anno:%d\n", f[n-1].anno);
                        printf("Durata:%d\n", f[n-1].durata);
                        printf("Rating:%d\n", f[n-1].rating);
                        printf("Sottotitolato:%d\n", f[n-1].sott);
                        printf("\n\n");
                    }
                    system("pause");
                break;
                case '2':
                    /* Confronto esatto tra il testo inserito e il titolo
                       memorizzato in ogni elemento dell'archivio. */
                    system("cls");
                    printf("******RICERCA FILM PER TITOLO******\n\n");
                    printf("Digitare il titolo del film:  ");
                    fflush(stdin);
                    gets(strinp);
                    for(i=0;i<cont;i++)
                    {
                        if(strcmp(strinp,f[i].titolo)==0)
                        {
                            printf("Titolo:%s\n", f[i].titolo);
                            printf("Id:%d\n", f[i].id);
                            printf("Regista:%s\n", f[i].regista);
                            printf("Genere:%s\n", f[i].genere);
                            printf("Anno:%d\n", f[i].anno);
                            printf("Durata:%d\n", f[i].durata);
                            printf("Rating:%d\n", f[i].rating);
                            printf("Sottotitolato:%d\n", f[i].sott);
                        }
                    }
                    system("pause");
                break;
                case '3':
                    /* Cerca una corrispondenza esatta del nome del regista. */
                    system("cls");
                    printf("******RICERCA FILM PER REGISTA******\n\n");
                    printf("Digitare il cognome e nome del regista:  ");
                    fflush(stdin);
                    gets(strinp);
                    printf("\n\n");
                    for(i=0;i<cont;i++)
                    {
                        if(strcmp(strinp,f[i].regista)==0)
                        {
                            printf("Regista:%s\n", f[i].regista);
                            printf("Titolo:%s\n", f[i].titolo);
                            printf("Id:%d\n", f[i].id);
                            printf("Genere:%s\n", f[i].genere);
                            printf("Anno:%d\n", f[i].anno);
                            printf("Durata:%d\n", f[i].durata);
                            printf("Rating:%d\n", f[i].rating);
                            printf("Sottotitolato:%d\n", f[i].sott);
                            printf("\n\n");
                        }
                    }
                    system("pause");
                break;
                case '4':
                    /* Cerca una corrispondenza esatta del genere indicato. */
                    system("cls");
                    printf("******RICERCA FILM PER GENERE******\n\n");
                    printf("Inserire il genere che si vuole cercare:  ");
                    fflush(stdin);
                    gets(strinp);
                    printf("\n\n");
                    for(i=0;i<cont;i++)
                    {
                        if(strcmp(strinp,f[i].genere)==0)
                        {
                            printf("Genere:%s\n", f[i].genere);
                            printf("Regista:%s\n", f[i].regista);
                            printf("Titolo:%s\n", f[i].titolo);
                            printf("Id:%d\n", f[i].id);
                            printf("Anno:%d\n", f[i].anno);
                            printf("Durata:%d\n", f[i].durata);
                            printf("Rating:%d\n", f[i].rating);
                            printf("Sottotitolato:%d\n", f[i].sott);
                            printf("\n\n");
                        }
                    }
                    system("pause");
                break;
                case '5':
                    /* Confronta l'anno richiesto con l'anno di ogni film. */
                    system("cls");
                    printf("******RICERCA FILM PER ANNO******\n\n");
                    printf("Inserire l'anno di produzione del film:  ");
                    scanf("%d",&n);
                    while(n<=1900 || n>2025)
                    {
                        printf("Anno non valido! \n");
                        printf("\nAnno uscita: ");
                        scanf("%d",&n);
                    }
                    printf("\n\n");
                    for(i=0;i<cont;i++)
                    {
                        if(n==f[i].anno)
                        {
                            printf("Anno:%d\n", f[i].anno);
                            printf("Genere:%s\n", f[i].genere);
                            printf("Regista:%s\n", f[i].regista);
                            printf("Titolo:%s\n", f[i].titolo);
                            printf("Id:%d\n", f[i].id);
                            printf("Durata:%d\n", f[i].durata);
                            printf("Rating:%d\n", f[i].rating);
                            printf("Sottotitolato:%d\n", f[i].sott);
                            printf("\n\n");
                        }
                    }
                    system("pause");
                break;
                case '6':
                    /* Cerca tutti i film che hanno la durata richiesta. */
                    system("cls");
                    printf("******RICERCA FILM PER DURATA******\n\n");
                    printf("Inserire la durata del film:  ");
                    scanf("%d",&n);
                    while(n<0 || n>511)
                    {
                        printf("Durata non valida! \n");
                        printf("\nDurata: ");
                        scanf("%d",&n);
                    }
                    printf("\n\n");
                    for(i=0;i<cont;i++)
                    {
                        if(n==f[i].durata)
                        {
                            printf("Durata:%d\n", f[i].durata);
                            printf("Anno:%d\n", f[i].anno);
                            printf("Genere:%s\n", f[i].genere);
                            printf("Regista:%s\n", f[i].regista);
                            printf("Titolo:%s\n", f[i].titolo);
                            printf("Id:%d\n", f[i].id);
                            printf("Rating:%d\n", f[i].rating);
                            printf("Sottotitolato:%d\n", f[i].sott);
                            printf("\n\n");
                        }
                    }
                    system("pause");
                break;
                case '7':
                    /* Cerca tutti i film con il rating scelto dall'utente. */
                    system("cls");
                    printf("******RICERCA FILM PER RATING******\n\n");
                    printf("Inserire il rating del film:  ");
                    scanf("%d",&n);
                    while(n<1 || n>5)
                    {
                        printf("Esprimere un rating da 1 a 5! \n");
                        printf("\nRating: ");
                        scanf("%d",&n);
                    }
                    printf("\n\n");
                    for(i=0;i<cont;i++)
                    {
                        if(n==f[i].rating)
                        {
                            printf("Rating:%d\n", f[i].rating);
                            printf("Durata:%d\n", f[i].durata);
                            printf("Anno:%d\n", f[i].anno);
                            printf("Genere:%s\n", f[i].genere);
                            printf("Regista:%s\n", f[i].regista);
                            printf("Titolo:%s\n", f[i].titolo);
                            printf("Id:%d\n", f[i].id);
                            printf("Sottotitolato:%d\n", f[i].sott);
                            printf("\n\n");
                        }
                    }
                    system("pause");
                break;
                }
            }
        break;
        case '4':
            /* Prima di calcolare un estremo si controlla che esistano dati.
               Il menu successivo determina se cercare il rating minimo o massimo. */
            system("cls");
            printf("******MENU DI SCELTA******\n");
            printf("1 - VISUALIZZAZIONE FILM CON RATING MINIMO\n");
            printf("2 - VISUALIZZAZIONE FILM CON RATING MASSIMO\n");

            /* Controllo prima che ci siano film, per evitare di cercare
               il minimo o il massimo in una lista vuota. */
            if(cont==0)
            {
                printf("\nLista film vuota.\n");
                system("PAUSE");
                break;
            }

            fflush(stdin);
            scelta=getchar();
            while(scelta!='1'&&scelta!='2')
            {
                fflush(stdin);
                printf("\nERRORE! Scelta non valida.\nReinserire:  ");
                scelta=getchar();
            }

            switch (scelta)
            {
            case '1':
                /* Il primo rating viene usato come riferimento iniziale.
                   Poi viene confrontato con tutti gli altri rating. */
                min=f[0].rating;
                for(i=1;i<cont;i++)
                {
                    if(f[i].rating<min)
                        min=f[i].rating;
                }

                printf("\nFILM CON RATING MINIMO (%d):\n\n",min);

                /* Stampa i dati del film corrente, non quelli dell'ultimo
                   ID memorizzato nella variabile n. */
                for(i=0;i<cont;i++)
                {
                    if(f[i].rating==min)
                    {
                        printf("Rating:%d\n", f[i].rating);
                        printf("Id:%d\n", f[i].id);
                        printf("Titolo:%s\n", f[i].titolo);
                        printf("Regista:%s\n", f[i].regista);
                        printf("Genere:%s\n", f[i].genere);
                        printf("Anno:%d\n", f[i].anno);
                        printf("Durata:%d\n", f[i].durata);
                        printf("Sottotitolato:%s\n", f[i].sott==1?"si":"no");
                        printf("\n\n");
                    }
                }
                system("PAUSE");
            break;

            case '2':
                /* Il primo rating viene usato come riferimento iniziale.
                   Poi si aggiorna il massimo quando si trova un valore maggiore. */
                max=f[0].rating;
                for(i=1;i<cont;i++)
                {
                    if(f[i].rating>max)
                        max=f[i].rating;
                }

                printf("\nFILM CON RATING MASSIMO (%d):\n\n",max);

                /* Stampa i dati del film corrente. */
                for(i=0;i<cont;i++)
                {
                    if(f[i].rating==max)
                    {
                        printf("Rating:%d\n", f[i].rating);
                        printf("Id:%d\n", f[i].id);
                        printf("Titolo:%s\n", f[i].titolo);
                        printf("Regista:%s\n", f[i].regista);
                        printf("Genere:%s\n", f[i].genere);
                        printf("Anno:%d\n", f[i].anno);
                        printf("Durata:%d\n", f[i].durata);
                        printf("Sottotitolato:%s\n", f[i].sott==1?"si":"no");
                        printf("\n\n");
                    }
                }
                system("PAUSE");
            break;
            }
        break;
        default:
            printf("\n\nUSCITA DAL PROGRAMMA EFFETTUATA.\n\n");
            return 0;
        }
    }
}

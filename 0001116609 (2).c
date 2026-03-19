/*Riccardo Cornacchia matricola: 0001116609 classe A riccardo.cornacchia@studio.unibo.it*/
#include<stdio.h>
#include<stdlib.h>
#include<assert.h>
#include<limits.h>

/*STRUTTURA CHE IDENTIFICA UN ARCO DEL GRAFO NELLA LISTA DI ADIACENZA*/
typedef struct Arco
{
    int costo;
    int nodo_sor;
    int nodo_des;
    struct Arco *next;
}Arco;

/*STRUTTURA PER LA CREAZIONE DEL GRAFO MEDIANTE LISTA DI ADIACENZA*/
typedef struct Grafo
{
    int numero_nodi;
    int numero_archi;
    Arco **testa;
}Grafo;

/*FUNZIONE CHE MI PERMETTE DI LEGGERE I DATI DAL FILE FORNITO IN INPUT. IN costo_cell SAlVO IL COSTO FISSO PER OGNI CELLA ATTRAVERSATA,
IN costo_height SALVO IL COSTO ULTERIORE PER CALCOLARE IL COSTO DI PASSAGGIO TRA CELLE ADIACENTI, IN n E m SALVO IL NUMERO DI RIGHE E COLONNE
RISPETTIVAMENTE E H è LA MATRICE IN CUI SONO SALVATE LE ALTEZZE MEDIE SUL LIVELLO DEL MARE DELLE CELLE */
void leggi_dati(unsigned int *costo_cell, unsigned int *costo_height, unsigned int *n, unsigned int *m, int H[250][250], FILE *file)
{
    int i;
    int j;

    if(fscanf(file, "%u", costo_cell) == 1 && fscanf(file, "%u", costo_height) == 1 && fscanf(file, "%u", n) == 1 && fscanf(file, "%u", m) == 1)
    {
        for(i = 0;i < *n; i++)
        {
            for(j = 0;j < *m; j++)
            {
                fscanf(file, "%d", &H[i][j]);
            }
        }
    }
}

/*FUNZIONE CHE CREA IL GRAFO, RAPPRESENTATO DA UNA LISTA DI ADIACENZA. DICHIARO LA VARIABILE grafo, PUNTATORE A UNA STRUTTURA GRAFO, E INIZIALIZZO
 TUTTI GLI ELEMENTI DELLA STRUTTURA*/
Grafo *crea_grafo(int numero_nodi)
{
    int i;
    Grafo *grafo;
    grafo = (Grafo*)malloc(sizeof(Grafo));
    assert(grafo != NULL);
    assert(numero_nodi > 0);

    grafo->numero_nodi = numero_nodi;
    grafo->numero_archi = 0;
    grafo->testa = (Arco**)malloc(sizeof(Arco*) * numero_nodi);
    assert(grafo->testa != NULL);

    for(i = 0; i < numero_nodi; i++)
    {
        grafo->testa[i] = NULL;
    }

    return grafo;
}

/*FUNZIONE CHE PERMETTE DI LIBERARE LA MEMORIA DAL GRAFO, ESEGUO QUINDI L'ELIMINAZIONE DI TUTTE LE CELLE RAPPRESENTANTI GLI ARCHI DEL GRAFO,
PER POI DEALLOCARE IL PUNTATORE AGLI ARCHI E INFINE ANCHE IL PUNTATORE ALLA STRUTTURA DI TIPO Grafo*/
void libera_grafo(Grafo *grafo)
{
    int k;
    Arco *temp;
    Arco *canc;

    assert(grafo != NULL);

    for (k = 0; k < grafo->numero_nodi; k++)
    {
        temp = grafo->testa[k];
        while (temp != NULL)
        {
            canc = temp->next;
            free(temp);
            temp = canc;
        }
    }

    free(grafo->testa);
    grafo->numero_nodi = 0;
    free(grafo);
}

/*FUNZIONE CHE AGGIUNGE UN ARCO AL GRAFO, ESEGUO QUINDI UN INSERIMENTO IN TESTA NELLA LISTA DI STRUTTURE COLLEGATE CORRISPONDENTI AL NODO SORGENTE*/
void aggiungi_arco(Grafo *grafo, int costo, int nodo_sor, int nodo_des)
{
    Arco *nuovo;

    nuovo = (Arco*)malloc(sizeof(Arco));
    assert(nuovo != NULL);

    nuovo->costo = costo;
    nuovo->nodo_sor = nodo_sor;
    nuovo->nodo_des = nodo_des;

    nuovo->next = grafo->testa[nodo_sor];
    grafo->testa[nodo_sor] = nuovo;

    grafo->numero_archi++;
}

/*FUNZIONE CHE DATO IN INPUT UN NODO, RESTITUISCE LA RIGA NELLA QUALE IL NODO SI TROVEREBBE
SE FOSSE UNA CELLA DI UNA TABELLA CON n RIGHE E m COLONNE*/
int calcola_riga(int nodo, int n, int m)
{
    int riga;
    int i;
    int flag;

    flag = 0;

    for(i = 0; i < n && flag == 0; i++)
    {
        if(nodo < m * (i+1))
        {
            riga = i;
            flag = 1;
        }
    }

    return riga;
}

/*FUNZIONE CHE DATO IN INPUT UN NODO, RESTITUISCE LA COLONNA NELLA QUALE IL NODO SI TROVEREBBE
SE FOSSE UNA CELLA DI UNA TABELLA CON n RIGHE E m COLONNE*/
int calcola_colonna(int nodo, int n, int m)
{
    int colonna;
    int i;
    int flag;

    flag = 0;

    for(i = 0; i < n && flag == 0; i++)
    {
        if(nodo < m * (i+1))
        {
            colonna = nodo - (i*m);
            flag = 1;
        }
    }

    return colonna;
}

/*FUNZIONE CHE RESTITUISCE IL COSTO O PESO DELL'ARCO TRA 2 NODI (prima e seconda). H PERMETTE DI CALCOLARE IL DISLIVELLO TRA I 2 NODI, n E m SONO
LE RIGHE E LE COLONNE DELLA GRIGLIA FORNITA IN INPUT, costo_cell E costo_height SONO I COSTI FISSI UTILI PER CALCOLARE IL COSTO DI PASSAGGIO TRA 2 NODI*/
long int calcola_costo(int H[250][250], int prima, int seconda, int n, int m, unsigned int costo_cell, unsigned int costo_height)
{
    long int costo;
    int riga1;
    int colonna1;
    int riga2;
    int colonna2;

    costo = 0;

    /*TROVO LE RIGHE E LE COLONNE CORRISPONDENTI AL NODO SORGENTE E A QUELLO DI DESTINAZIONE*/
    riga1 = calcola_riga(prima, n, m);
    colonna1 = calcola_colonna(prima, n, m);
    riga2 = calcola_riga(seconda, n, m);
    colonna2 = calcola_colonna(seconda, n, m);


    /* CALCOLARE IL COSTO DELL'ARCO CIOE: C_CELL + C_HEIGHT*(H[RIGA1][COLONNA1] - H[RIGA2][COLONNA2]) */
    costo = costo_cell + (costo_height * ((H[riga1][colonna1] - H[riga2][colonna2]) * (H[riga1][colonna1] - H[riga2][colonna2])));

    return costo;
}

/*RILASSAMENTO DI UN ARCO TRA 2 NODI, MI PERMETTE DI TROVARE IL PESO MINIMO PER GIUNGERE AD UNO SPECIFICO NODO*/
int rilassamento(int sorgente, int destinazione, int peso_singolo, long int peso[], int precedente[])
{
    if(peso[destinazione] > peso_singolo + peso[sorgente])
    {
        peso[destinazione] = peso_singolo + peso[sorgente];
        precedente[destinazione] = sorgente;
        return 0;
    }
    return 1;
}

/*FUNZIONE RICORSIVA CHE STAMPA IL CAMMINO MINIMO CIOè LE CELLE CHE SI DEVONO ATTRAVERSARE PER OTTENERE TALE CAMMINO. LO FACCIO GRAZIE AL VETTORE
precedente, NEL QUALE SONO SALVATI PER OGNI INDICE (AL QUALE CORRISPONDE UN NODO) IL NODO CHE LO PRECEDE NEL CAMMINO MINIMO*/
void stampa_cammino_minimo(int precedente[], int n, int m, int ultimo_nodo)
{
    int riga;
    int colonna;

    /*CASO BASE*/
    if(ultimo_nodo == -1)
        return;

    /*CHIAMATA RICORSIVA*/
    stampa_cammino_minimo(precedente, n, m, precedente[ultimo_nodo]);

    /*TROVO CELLE CORRISPONDENTI AI NODI*/
    riga = calcola_riga(ultimo_nodo, n, m);
    colonna = calcola_colonna(ultimo_nodo, n, m);

    /*STAMPO LE CELLE*/
    printf("%d %d\n", riga, colonna);
}

/*ALGORITMO DI BELLMAN-FORD PER TROVARE IL CAMMINO MINIMO. partenza E arrivo SONO RISPETTIVAMENTE IL NODO DI PARTENZA E QUELLO DI ARRIVO.
L'ALGORITMO è STATO OTTIMIZZATO GRAZIE ALLA VARIBILE flag: ESSA PERMETTE DI CONTARE LE VOLTE IN CUI IL RILASSAMENTO NON è AVVENUTO; SE IN UNA
FASE DI RILASSAMENTO DEGLI ARCHI NON è STATA EFFETTUATA ALCUNA MODIFICA, L'ALGORITMO SI BLOCCA*/
long int Bellman_Ford_cammino_minimo(Grafo *grafo, int partenza, int arrivo, int righe, int colonne)
{
    int numero_nodi;
    long int *peso; /*VETTORE CHE TIENE TRACCIA DEI PESI MIGLIORI PER OGNI NODO*/
    int *precedente;/*VETTORE CHE TIENE TRACCIA DEL NODO PRECEDENTE A OGNI SPECIFICO NODO*/
    int i;
    int j;
    Arco *temp;
    long int costo_totale;
    int flag;

    flag = 0;
    numero_nodi = grafo->numero_nodi;

    /*ALLOCO DINAMICAMENTE I VETTORI peso E precedente*/
    peso = (long int*)malloc(sizeof(long int) * numero_nodi);
    assert(peso != NULL);
    precedente = (int*)malloc(sizeof(int) * numero_nodi);
    assert(precedente != NULL);

    /*INIZIALIZZO I PESI A "INFINITO" (USO IL VALORE MASSIMO CHE PUò ASSUMERE UNA VARIABILE DI TIPO LONG INT)
    E IL VETTORE CHE MEMORIZZA I NODI PRECEDENTI A -1*/
    for(i = 0; i < numero_nodi; i++)
    {
        peso[i] = LONG_MAX;
        precedente[i] = -1;
    }
    peso[partenza] = 0;

    /*RILASSAMENTO DEGLI ARCHI*/
    for(i = 0; i < numero_nodi && flag < grafo->numero_archi; i++)
    {
        flag = 0;
        for(j = 0; j < numero_nodi; j++)
        {
            for(temp = grafo->testa[j]; temp != NULL; temp = temp->next)
            {
                flag += rilassamento(temp->nodo_sor, temp->nodo_des, temp->costo, peso, precedente);
            }
        }
    }
    /*IL COSTO TOTALE DEL PERCORSO è SALVATO NELL'ULTIMO INDICE DEL VETTORE peso*/
    costo_totale = peso[arrivo];

    /*STAMPO IL PERCORSO*/
    stampa_cammino_minimo(precedente, righe, colonne, arrivo);

    /*LIBERO SPAZIO IN MEMORIA*/
    free(peso);
    free(precedente);

    return costo_totale;
}

int main( int argc, char *argv[] )
{
    unsigned int costo_cell; /*C_cell*/
    unsigned int costo_height; /*C_height*/
    unsigned int n; /*RIGHE*/
    unsigned int m; /*COLONNE*/
    int H[250][250]; /*GRIGLIA*/
    int i;
    int j;
    long int costo_passaggio;
    long int costo_totale;
    Grafo *grafo;

    FILE *file;

    if (argc < 2) {
        fprintf(stderr, "Uso: %s input_file_name\n", argv[0]);
        return EXIT_FAILURE;
    }

    /*APRO IL FILE*/
    file = fopen(argv[1], "r");
    if (file == NULL)
    {
        fprintf(stderr, "Errore in aperura di \"%s\"\n", argv[1]);
        return EXIT_FAILURE;
    }

    /*INIZIALIZZO LE VARIABILI ALLE QUALI ASSEGNERò I DATI DA FILE*/
    costo_cell = 0;
    costo_height = 0;
    n = 0;
    m = 0;
    for(i = 0; i < 250; i++)
    {
        for(j = 0; j < 250; j++)
        {
           H[i][j] = 0;
        }
    }

    /*ACQUISISCO I DATI DAL FILE*/
    leggi_dati(&costo_cell, &costo_height, &n, &m, H, file);

    /*CHIUDO IL FILE*/
    fclose(file);

    /*CREO IL GRAFO RAPPRESENTATO MEDIANTE LISTA DI ADIACENZA*/
    grafo = crea_grafo(n * m);

    /*AGGIUNGO TUTTI GLI ARCHI DEL GRAFO E INSERISCO IL COSTO DELL'ARCO TRA UN NODO E L'ALTRO. ESSENDO UN GRAFO NON ORIENTATO, DEVO CONSIDERARE
    DUE ARCHI TRA DUE NODI CHE HANNO LO STESSO PESO MA VERSO OPPOSTO*/
    for(j = m; j <= m*n; j+=m)
    {
        for(i = j - m; i < (j-1); i++)
        {
            costo_passaggio = 0;
            costo_passaggio = calcola_costo(H, i, i+1, n, m, costo_cell, costo_height);

            aggiungi_arco(grafo, costo_passaggio, i, i+1);
            aggiungi_arco(grafo, costo_passaggio, i+1, i);

            if(i < (m*n)-m)
            {
                costo_passaggio = 0;
                costo_passaggio = calcola_costo(H, i, i+m, n, m, costo_cell, costo_height);
                aggiungi_arco(grafo, costo_passaggio, i, i+m);
                aggiungi_arco(grafo, costo_passaggio, i+m, i);
            }
        }
        if(i < (m*n)-m)
        {
            costo_passaggio = 0;
            costo_passaggio = calcola_costo(H, i, i+m, n, m, costo_cell, costo_height);
            aggiungi_arco(grafo, costo_passaggio, i, i+m);
            aggiungi_arco(grafo, costo_passaggio, i+m, i);
        }
    }

    costo_totale = 0;

    /*ACQUISISCO IL COSTO TOTALE DALL'ALGORITMO DI BELLMAN_FORD. (0 E (m*n)-1 SONO IL GRAFO DI PARTENZA E QUELLO DI ARRIVO*/
    costo_totale = Bellman_Ford_cammino_minimo(grafo, 0, (m*n)-1, n, m);

    /*AL COSTO TOTALE AGGIUNGO costo_cell PERCHé IL CAMMINO MINIMO SU K NODI PASSA PER K-1 ARCHI*/
    costo_totale += costo_cell;

    printf("-1 -1\n");

    printf("%ld\n", costo_totale);

    /*LIBERO LA MEMORIA ALLOCATA PER IL GRAFO*/
    libera_grafo(grafo);


    return 0;
}

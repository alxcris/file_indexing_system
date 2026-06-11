
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "structures.h"

int main()
{
    FILE *f = fopen("indexare.in", "r");
    FILE *g = fopen("indexare.out", "w");

    int numar_operatii;
    fscanf(f, "%d", &numar_operatii);

    //initialiam lista de fisiere;
    DList *lista = (DList*)malloc(sizeof(DList));

    if (lista == NULL) {
        return -1;
    }

    lista->length = 0; 
    lista->head = NULL;
    lista->tail = NULL;

    //initializam arborele
    Trie *arbore = (Trie*)malloc(sizeof(Trie));
    
    if (arbore == NULL) {
        return -1;
    }

    arbore->count = 0; 
    arbore->nrfii = 0;

    //punem fiecare litera ca NULL
    for (int i = 0; i < 26; i++) {
        arbore->child[i] = NULL;
    }

    char comanda_citita[256];
    //acum putem incepe citirea operatiilor
    for (int i = 0; i < numar_operatii; i++) {
        fscanf(f, "%s", comanda_citita);

        //daca comanda e de add, citim fisierul primit
        if (strcmp(comanda_citita, "ADD") == 0) {
            char id_primit[256];
            int relevanta;
            int nr_cuvinte;

            fscanf(f, "%s %d %d", id_primit, &relevanta, &nr_cuvinte);
            
            //alocam vectorul pentru cuvintele cheie
            char **cuvinte_cheie = (char**)malloc(nr_cuvinte * sizeof(char*));
            int neduplicat = 0; //nu trebuie sa avem duplicate in add

            for (int j = 0; j < nr_cuvinte; j++) {

                char cuvant[256];
                fscanf(f, "%s", cuvant);
                
                //vedem daca cuvantul curent e duplicat
                int duplicat = 0;

                //vedem daca cuvintele precedente"neduplicate" sunt duplicate
                for (int j = 0; j < neduplicat; j++) {
                    //daca gasim cuvantul in sir deja, e duplicat
                    if (strcmp(cuvinte_cheie[j], cuvant) == 0) {
    
                        duplicat = 1;
                        break;
                    }
                }
                //daca nu e duplicat il salvam in vector
                if (duplicat == 0) {
                    //alocam memorie cuvantului ca sa-l bagam in vector
                    cuvinte_cheie[neduplicat] = (char*)malloc(
                        (strlen(cuvant) + 1) * sizeof(char));

                    strcpy(cuvinte_cheie[neduplicat], cuvant);
                    neduplicat++; //numarul de neduplicate creste
                }
            }

            int rezultat = ADD(lista, arbore, relevanta, id_primit,
                neduplicat, cuvinte_cheie, g);
            
            if (rezultat == 1) {
                fprintf(g, "OK\n");
            }

            if (rezultat == 0) {
                fprintf(g, "EXISTS\n");
            }

            //acum eliberam vectorul de cuvinte cheie
            for (int j = 0; j < neduplicat; j++) {
                free(cuvinte_cheie[j]);
            }
            free(cuvinte_cheie); //eliberam tot vectorul
        }

        //daca comada e del, citim doar id-ul primit
        if (strcmp(comanda_citita, "DEL") == 0) {

            char id_primit[256];

            fscanf (f, "%s", id_primit);
            int rezultat = DEL(lista, arbore, id_primit, g);

            if (rezultat == 1) {
                fprintf(g, "OK\n");
            }

            if (rezultat == 0) {
                fprintf(g, "NOT FOUND\n");
            }
        } 
        
        //daca comanda e addkw citim si id-ul primit si cuvantul nou
        if (strcmp(comanda_citita, "ADDKW") == 0) {
            char id_primit[256];
            char cuvant[256];

            fscanf(f, "%s %s", id_primit, cuvant);
            ADDKW(lista, arbore, id_primit, cuvant, g);
        }

        //daca comanda delkw, citim id-ul primit si cuvantul de sters
        if (strcmp(comanda_citita, "DELKW") == 0) {
            char id_primit[256];
            char cuvant[256];

            fscanf(f, "%s %s", id_primit, cuvant);
            DELKW(lista, arbore, id_primit, cuvant, g);
        }

        //daca comanda e find,citim doar cuvantul cautat
        if (strcmp(comanda_citita, "FIND") == 0) {
            char cuvant[256];

            fscanf(f, "%s", cuvant);
            FIND(lista, arbore, cuvant, g);
        }
        
        //daca comanda e topk, citim cuvantul cautat si numarul de afisari
        if (strcmp(comanda_citita, "TOPK") == 0) {
            char cuvant[256];
            int k;

            fscanf(f, "%s %d", cuvant, &k);
            TOPK(arbore, cuvant, k, g);
        }

        //daca comanda e print,doar printam in fisier elementel
        if (strcmp(comanda_citita, "PRINT") == 0) {
            PRINT(lista, arbore, g);
        }

        //daca comanda e prefix, citim prefixul ignoart
        if (strcmp(comanda_citita, "PREFIX") == 0) {
            char prefix[256];

            fscanf(f, "%s", prefix);
            PREFIX(lista, arbore, prefix, g);
        }
    }

    //dupa ce am terminat inchidem fisierel
    fclose(f);
    fclose(g);

    //acum eliberam memoria din trie si lista de fisiere;
    lista->length = 0; 
    lista->head = NULL;
    lista->tail = NULL;
    
    free(lista);

    arbore->count = 0; 
    arbore->nrfii = 0;

    for (int i = 0; i < 26; i++) {
        arbore->child[i] = NULL;
    }

    free(arbore);

    return 0; //am terminat
}

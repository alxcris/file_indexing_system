#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "structures.h"

//facem o functie pentru initializarea listei
void initializare_lista(DList **lista)
{
    (*lista) = (DList*)malloc(sizeof(DList)); //alocam memorie pentru lista

    if (*lista == NULL) {
        return;
    }

    (*lista)->head = NULL;
    (*lista)->tail = NULL;
    (*lista)->length = 0;

    return;
}

//facem o functie de initializare pentru fiecare nod adaugat in trie
void initializare_nod_trie(Trie **nod_trie)
{
    (*nod_trie) = (Trie*)malloc(sizeof(Trie)); //alocam memorie pentru nod

    if (*nod_trie == NULL) {
        return;
    }

    (*nod_trie)->count = 0;
    (*nod_trie)->nrfii = 0;
    (*nod_trie)->lista_fisier = NULL;

    //initializam fiecare child
    for (int i = 0; i < 26; i++) {
        (*nod_trie)->child[i] = 0;
    }
    return;
}

//facem o functie care adauga in lista un nod pentru fisier
int adaugare_fisier(DList *lista, int relevanta_primita, 
    char *identificator, int nr_cuvinte, char **vector_cuvant)
{
    if (lista == NULL) {
        return -1;
    }

    //trecem prin lista sa vedem daca avem deja identificatorul in ea
    node *nod = lista->head;

    for (int i = 0; i < lista->length; i++) {
        //daca am gasit identificatorul,returnam 0
        if (nod->id != NULL && strcmp(nod->id, identificator) == 0) {
            return 0;
        }

        nod = nod->next;//daca nu sunt egale,trecem la urmatorul nod
    }

    //daca nu am gasit identificatorul,bagam fisierul in lista
    node *fisier = (node*)malloc(sizeof(node));//facem nod pentru adaugare
    fisier->relevanta = relevanta_primita; //copiem relevanta in nod
    
    fisier->id = (char*)malloc((strlen(identificator) + 1) * sizeof(char));
    strcpy(fisier->id, identificator); //copiem identificatorul in nod
    
    //adaugam numarul de cuvinte
    fisier->nr_cuvinte_cheie = nr_cuvinte;

    //alocam memorie pentru vectorul de cuvinte
    fisier->cheie = (char**)malloc(nr_cuvinte * sizeof(char*));

    //parcurgem vectorul de cuvinte si alocam memorie pentru fiecare cuvant
    for (int i = 0; i < nr_cuvinte; i++) {

        fisier->cheie[i] = (char*)malloc((strlen(vector_cuvant[i])  + 1)
        * sizeof(char));

        //salvam cuvantul in nod
        strcpy(fisier->cheie[i], vector_cuvant[i]);
    }
    
    //daca lista e doar initializata,primul nod e fisierul adaugat
    if (lista->head == NULL) {
        lista->head = fisier;

        lista->head->prev = NULL;
        lista->head->next = NULL;
    
        lista->tail = fisier;
        lista->tail->next = NULL;

        lista->tail->prev = NULL;
        lista->length++; //marimea listei devine 1;
        
        return 1;
    }

    fisier->next = NULL; //deoarece e ultimul nod
    fisier->prev = lista->tail; //arata spre penultimul nod

    lista->tail->next = fisier; //arata spre ultimul nod
    lista->tail = fisier; //tail devine ultimul nod

    lista->length++; //marim numarul de noduri din lista
    return 1; //s-a terminat adaugarea
}

int stergere_cuvant_trie(Trie *nod_curent, char *de_sters, int nivel)
{
    if (nod_curent == NULL) {
        return 0; 
    }

    //daca am ajuns la ultima litera,stergem cuvantul
    if (nivel == strlen(de_sters)) {

        nod_curent->count = 0;//nu mai este final de cuvant
        ///daca e ultima litera din trie il putem sterge
        if (nod_curent->nrfii == 0) {
            return 1; 
        } else {
            return 0; //daca mai are fii,face parte din alt cuvant
        }
    }

    //daca nu am ajuns la final,coboram prin trie
    int litera = de_sters[nivel] - 97; //aducem din ascii in 0-26

    if (stergere_cuvant_trie(nod_curent->child[litera]
        , de_sters, nivel + 1) != 0) {
        
        //daca se returneaza 1,nodul de sub trebuie sters
        free(nod_curent->child[litera]);
        nod_curent->child[litera] = NULL;
        nod_curent->nrfii--;
        
        //daca nodul actual e ultimul acum si nu e final de cuvant,il stergem
        if (nod_curent->nrfii == 0 && nod_curent->count == 0) {
            return 1;
        }
    }
    return 0; //aici se opreste stergerea
}

void parcurgere_trie(DList *lista, Trie *nod_arbore, 
    char *cuvant, int nivel, FILE *g)
{
    //daca am ajuns la un nod null, ne oprim
    if (nod_arbore == NULL) {
        return;
    }

    //daca avem cuvinte la nodul curent, afisam fisierele in ordine
    if (nod_arbore->count > 0) {

        cuvant[nivel] = 0; //am gasit finalul unui cuvant nou

        //luam un vector de cuvinte ca sa stim in ce ordine afisam fisierele
        char **fisiere_id = (char**)malloc(lista->length * sizeof(char*));
        referinta_nod *ref = nod_arbore->lista_fisier;
        int contor_vector = 0;

        //trecem prin lista de referinte sa vedem fisierele care au cuvantul
        while (ref != NULL) {

            //salvam id-ul in vectorul de cuvinte pentru id
            fisiere_id[contor_vector] = (char*)malloc(sizeof(char) *
                strlen(ref->referinta_fisier->id) + 1); //memorie pentru cuvant

            strcpy(fisiere_id[contor_vector], ref->referinta_fisier->id);
            ref = ref->next;

        contor_vector++; //marim numarul de cuvinte
        }

        //acum sortam vectorul lexicografic cu bubble sort
        for (int i = 0; i < contor_vector; i++) {

            for (int j = i + 1; j < contor_vector; j++) {

                //daca primul sir e mai mare ca al doilea,le interschimbam
                if (strcmp(fisiere_id[i], fisiere_id[j]) > 0) {

                    //facem interschimbarea intre id-uri
                    char *aux = fisiere_id[i]; //aux tine postul sirului 1
                    fisiere_id[i] = fisiere_id[j]; //sirul 1 devine sirul 2
                    fisiere_id[j] = aux; //sirul 2 devine sirul 1
                }
            }
        }
        //acum facem afisarea fisierelor
        fprintf(g, "%s %d", cuvant, contor_vector);

        for (int i = 0; i < contor_vector; i++) {
            fprintf(g, " %s", fisiere_id[i]);
        }
        fprintf(g, "\n"); //pentru urmatoarea functie apelata in viitor

        //dupa ce am facut afisarea,eliberam vectorul de cuvinte pentru id
        //mai intai eliberam fiecare cuvant in parte
        for (int i = 0; i < contor_vector; i++) {
            free(fisiere_id[i]);
        }
        free(fisiere_id); //elibeam tot vectorul acum
    }

    //acum trecem la nodul urmator din trie, recursiv
    for (int i = 0; i < 26; i++) {

        //trecem la urmatoarele cuvinte
        if (nod_arbore->child[i] != NULL) {
            cuvant[nivel] = i + 97; //facem conversia literei din 0-26 in ascii
            parcurgere_trie(lista, nod_arbore->child[i], cuvant, nivel + 1, g);
        }
    }
}

void adaugare_heap(Heap *vector_heap, referinta_nod *ref)
{
    if (vector_heap == NULL) {
        return;
    }

    int oprire = 0; //daca am gasit pozitia lui ref ne oprim
    int contor = vector_heap->nr_fisiere;
    
    //bagam ref in ultima pozitie a lui vector_heap
    vector_heap->vector_referinte[contor] = ref;
    vector_heap->nr_fisiere++; //se mareste numarul de elemente

    //acum parcurgem heapul pana dam de un parinte mai mare ca ref
    while (contor != 0 && oprire == 0) {
        
        referinta_nod *tata = vector_heap->vector_referinte[(contor - 1) / 2];

        //daca scorul parintelui e mai mic le interschimbam
        if (tata->referinta_fisier->relevanta <
            ref->referinta_fisier->relevanta) {

            //facem interschimbare
            referinta_nod *aux =
            vector_heap->vector_referinte[(contor - 1) / 2];

            vector_heap->vector_referinte[(contor - 1) / 2]
            = vector_heap->vector_referinte[contor];

            vector_heap->vector_referinte[contor] = aux;
        }

        //daca parintele e egal cu copilul, verificam lexicografic
        if (tata->referinta_fisier->relevanta ==
            ref->referinta_fisier->relevanta) {

            //daca parintele e mai mare ca child lexicografic,ii interschimbam
            if (strcmp(tata->referinta_fisier->id,
                ref->referinta_fisier->id) > 0) {

                //facem interschimbare
                referinta_nod *aux =
                vector_heap->vector_referinte[(contor - 1) / 2];

                vector_heap->vector_referinte[(contor - 1) / 2]
                = vector_heap->vector_referinte[contor];

                vector_heap->vector_referinte[contor] = aux;
            }
        }

        //daca copilul e mai mic ca tatal,oprire devine 1
        if (ref->referinta_fisier->relevanta <
            tata->referinta_fisier->relevanta) {

            oprire = 1;
        }

        if (tata->referinta_fisier->relevanta ==
            ref->referinta_fisier->relevanta) {

            //daca parintele e mai mic ca copilul lexicografic,ne oprim
            if (strcmp(tata->referinta_fisier->id,
                ref->referinta_fisier->id) < 0) {

                oprire = 1;
            }
        }

        //daca am ajuns la pozitia porivita, ne oprim
        if (oprire == 1) {
            return;
        }

        contor = (contor - 1) / 2; //scadem contorul
    }
}


void adaugare_fisier_prefix(Trie *nod, char **cuvinte_fisier, int *contor)
{
    if (nod == NULL) {
        return;
    }
    
    //daca am ajuns la finalul unui cuvant,salvam referintele la fisiere
    if (nod->count > 0) {

        referinta_nod *ref = nod->lista_fisier;

        //parcurgem lista de fisiere
        while (ref != NULL) {
            int exista = 0; //are rolul de a verifica daca nu e deja in vector
            
            //vedem daca avem duplicate
            for (int i = 0; i < *contor; i++) {
                //daca am gasit cuvantul deja in vectorul cuvinte, nu-l salvam
                if (strcmp(cuvinte_fisier[i], ref->referinta_fisier->id) == 0){

                    exista = 1; 
                    break;
                }
            }
            
            //daca nu exista fisierul,il adaugam in vectorul nostru de cuvinte
            if (exista == 0) {

                //alocam memorie pentru id-ul fisierului
                cuvinte_fisier[*contor] = (char*)malloc((strlen
                    (ref->referinta_fisier->id) + 1) * sizeof(char));

                //copiem in vector id-ul fisierului
                strcpy(cuvinte_fisier[*contor], ref->referinta_fisier->id);
                (*contor)++; //contorul de fisiere gasite creste
            }
            ref = ref->next; //trecem la urmatorul fisier
        }
    }
    
    //apelam recursiv arborele
    for (int i = 0; i < 26; i++) {

        if (nod->child[i] != NULL) {
            adaugare_fisier_prefix(nod->child[i], cuvinte_fisier, contor);
        }
    }
}


int ADD(DList *lista, Trie *arbore, int relevanta_primita, 
    char *identificator, int nr_cuvinte, char **vector_cuvant, FILE *g)
{
    if (lista == NULL || arbore == NULL) {
        return -1;
    }

    //adaugam in lista fisierul primit
    int verificare_id = adaugare_fisier(lista, relevanta_primita,
    identificator, nr_cuvinte, vector_cuvant);

    if (verificare_id == 0) {
        return 0; //avem deja fisierul
    }
    //luam ultimul fisier si il bagam in arbore
    node *fisier = lista->tail;

    //parcurgem fiecare cuvant cheie ca sa il putem baga in arbore
    for (int i = 0; i < fisier->nr_cuvinte_cheie; i++) {
        //parcurgem fiecare litera pentru a o baga in arbore
        Trie *nod_adaugat = arbore;

        for (int j = 0; j < strlen(fisier->cheie[i]); j++) {
            //transformam din ascii in 0-25
            int litera = fisier->cheie[i][j] - 97;

            //daca nu exista litera curenta,o initializam
            if (nod_adaugat->child[litera] == 0) {
                initializare_nod_trie(&(nod_adaugat->child[litera]));
                nod_adaugat->nrfii++; //s-a mai adaugat un fiu la nodul curent
            }

            nod_adaugat = nod_adaugat->child[litera]; //trecem la nodul urmator
        }

        //acum ca suntem la final,facem referinta spre fisier
        nod_adaugat->count = 1; //s-a format cuvant
        
        //adaugam referinta in lista
        referinta_nod *ref = (referinta_nod*)malloc(sizeof(referinta_nod));
        ref->referinta_fisier = fisier; //aici se afla fisierul

        ref->next = nod_adaugat->lista_fisier;
        nod_adaugat->lista_fisier = ref;
    }
    return 1; //s-a adaugat cuvant
}

int DEL(DList *lista, Trie *arbore, char *id_primit, FILE *g)
{
    if (lista == NULL || arbore == NULL) {
        return -1;
    }

    //daca lista e goala,n-avem ce sa stergem
    if (lista->length == 0) {
        return 0;
    }

    //mai intai trecem prin lista sa vedem daca gasim id-ul primit
    node *cautare_id = lista->head;

    for (int i = 0; i < lista->length; i++) {
        //daca am ajuns la final si nu am gasit id-ul, returnam 0
        if (i == lista->length - 1 && strcmp(cautare_id->id, id_primit) != 0) {
            return 0; //in main se afiseaza not found
        }
        
        //daca am gasit id-ul cautat,pastram nodul si iesim din for
        if (strcmp(cautare_id->id, id_primit) == 0) {
            break;
        }

        //daca nu gasim id-ul in nodul curent,trecem la urmatorul
        if (strcmp(cautare_id->id, id_primit) != 0) {
            cautare_id = cautare_id->next;
        }

    }

    //acum trecem prin arbore pana ajungem la final sa-i scoatem referinta
    for (int i = 0; i < cautare_id->nr_cuvinte_cheie; i++) {
        Trie *nod_arbore = arbore; //ca sa trecem prin fiecare cuvant

        //trecem prin cuvant
        for (int j = 0; j < strlen(cautare_id->cheie[i]); j++) {
            int litera = cautare_id->cheie[i][j] - 97;

            nod_arbore = nod_arbore->child[litera];
        }
        /*
        acum ca suntem la final in scoatem din lista
        */ 
        if (nod_arbore->count > 0) {
            //salvam nodul trecut ca sa face stergerea
            referinta_nod *nod_curent = nod_arbore->lista_fisier;
            referinta_nod *nod_prev = NULL; 
 
            int sters = 0; //pentru a stii cand oprim trecerea prin lista

            //trecem prin lista de referinta
            while (nod_curent != NULL && sters == 0) {
                //daca am gasit id-ul,il stergem din lsita
                if (strcmp(nod_curent->referinta_fisier->id, id_primit) == 0) {
                    //daca prev e null,suntem la primul nod
                    if (nod_prev == NULL) {

                        nod_arbore->lista_fisier = nod_curent->next;

                    } else {
                        //daca nodul nu e primul, facem trecerea la next next
                        nod_prev->next = nod_curent->next;
                    }

                    referinta_nod *aux = nod_curent;
                    nod_curent = nod_curent->next;

                    free(aux); //eliberam din memorie nodul curent
                    sters = 1; //am sters deci oprim parcurgerea

                } else {
                //trecem la urmatoarele noduri daca nu am gasit inca id-ul
                nod_prev = nod_curent;
                nod_curent = nod_curent->next;
                }
            }
            /*
            daca cuvantul era singurul din lista de referinte,
            stergem cuvantul cu totul din arbore
            */
            if (nod_arbore->lista_fisier == NULL) {
                Trie *stergere_cuvant = arbore;
                stergere_cuvant_trie(stergere_cuvant, cautare_id->cheie[i], 0);
            }
        }
    }
    //dupa ce am terminat cu tot,putem sterge si fisierul din lista
    //daca lista are un element il stergem cu totul
    if (lista->length == 1) {
        //eliberam tot din memorie si dam free la nod
        lista->head->relevanta = 0; //eliberam relevanta

        for (int i = 0; i < lista->head->nr_cuvinte_cheie; i++) {
            //verificam sa nu fie null, a nu putem da free la null
            if (lista->head->cheie[i] != NULL) {
                free(lista->head->cheie[i]);
            }
        }

        free(lista->head->cheie); //eliberam vectorul cu totul
        free(lista->head->id); //eliberam id-ul

        lista->head->nr_cuvinte_cheie = 0; //eliberam numarul de cuvinte cheie
        lista->length--; //lista nu mai are noduri
        
        free(lista->head); //eliberam headul

        lista->head = NULL; //ca sa nu mai pointeze spre nimic
        lista->tail = NULL; //la fel ca la head

        return 1; //am sters fisierul
    }
    //daca lista nu are doar un element,verificam daca acesta e head sau tail 
    node *fisier_sters = cautare_id;

    //daca fisierul este primul,il stergem si facem urmatorul head
    if (fisier_sters->prev == NULL) {

        fisier_sters->relevanta = 0; //eliberam relevanta

        //dam free id-ului si cuvintelor ca sunt alocate cu malloc
        for (int i = 0; i < fisier_sters->nr_cuvinte_cheie; i++) {
            //verificam sa nu fie null, a nu putem da free la null
            if (fisier_sters->cheie[i] != NULL) {
                free(fisier_sters->cheie[i]);
            }
        }

        free(fisier_sters->cheie); //eliberam vectorul cu totul
        free(fisier_sters->id); //eliberam id-ul

        fisier_sters->nr_cuvinte_cheie = 0; //eliberam numarul de cuvinte cheie
        cautare_id = cautare_id->next; //trecem la urmatorul nod ca sa-l salvam

        lista->head = cautare_id;
        lista->head->prev = NULL; //nu mai pointeaza la nimic
        lista->length--; //lista are cu un nod mai putin

        free(fisier_sters); //eliberam memoria
        return 1; //am sters fisierul
    }

    //daca fisierul e la final,il stergem si atat.
    if (fisier_sters->next == NULL) {

        fisier_sters->relevanta = 0; //eliberam relevanta

        //dam free id-ului si cuvintelor ca sunt alocate cu malloc
        for (int i = 0; i < fisier_sters->nr_cuvinte_cheie; i++) {
            //verificam sa nu fie null, a nu putem da free la null
            if (fisier_sters->cheie[i] != NULL) {
                free(fisier_sters->cheie[i]);
            }
        }

        free(fisier_sters->cheie); //eliberam vectorul cu totul
        free(fisier_sters->id); //eliberam id-ul

        fisier_sters->nr_cuvinte_cheie = 0; //eliberam numarul de cuvinte cheie
        lista->tail = fisier_sters->prev; //mutam tail pe penultiml nod

        lista->tail->next = NULL; //nu mai pointeaza la nimic
        lista->length--;

        free(fisier_sters); //eliberam memoria
        return 1; //am sters fisierul
    }

    //daca fisierul e la mijloc,facem prev sa pointeze la next si invers
    fisier_sters->relevanta = 0; //eliberam relevanta

    //dam free id-ului si cuvintelor ca sunt alocate cu malloc
    for (int i = 0; i < fisier_sters->nr_cuvinte_cheie; i++) {
        //verificam sa nu fie null, a nu putem da free la null
        if (fisier_sters->cheie[i] != NULL) {
            free(fisier_sters->cheie[i]);
        }
    }

    free(fisier_sters->cheie); //eliberam vectorul cu totul
    free(fisier_sters->id); //eliberam id-ul

    fisier_sters->nr_cuvinte_cheie = 0; //eliberam numarul de cuvinte cheie
    cautare_id->prev->next = cautare_id->next; //prev->next pointeaza la next

    cautare_id->next->prev = cautare_id->prev; //next->prev pointeaza la prev
    lista->length--;
    
    free(fisier_sters); //il stergem din memorie
    return 1; //am sters fisierul
}

void ADDKW(DList *lista, Trie *arbore, char *id_primit,
    char *cuvant_nou, FILE *g)
{
    if (lista == NULL || arbore == NULL) {
        return;
    }

    //cautam sa vedem daca avem fisierul primit in lista(verificam prin id)
    node *cautare_id = lista->head;
    int ok = 0; //ok are rolul sa ne zica daca am gasit fisierul

    for (int i = 0; i < lista->length; i++) {

        //daca am gasit id-ul,verificam cuvantul nou
        if (strcmp(cautare_id->id, id_primit) == 0) {

            ok = 1; //am gasit
            //pentru cuvant, trecem prin vectorul de chei sa vedem daca e deja
            for (int j = 0; j < cautare_id->nr_cuvinte_cheie; j++) {

                //daca am gasit cuvantul in vector, afisam OK si gata
                if(strcmp(cautare_id->cheie[j], cuvant_nou) == 0) {
                    fprintf(g, "OK\n");
                    return; 
                }
            }
            //daca nu am gasit cuvantul in vector,realocam memoria vectorului
            cautare_id->nr_cuvinte_cheie++; //pentru ca adaugam un cuvant nou

            cautare_id->cheie = (char**)realloc
            (cautare_id->cheie, cautare_id->nr_cuvinte_cheie * sizeof(char*)); 

            //acum salvam cuvantul nou in vector
            int lungime_cuvant = strlen(cuvant_nou) + 1; //si pentru '/0';
            int contor = cautare_id->nr_cuvinte_cheie - 1;

            cautare_id->cheie[contor] = (char*)
                malloc(sizeof(char) * lungime_cuvant); //alocam memorie sirului
            
            strcpy(cautare_id->cheie[contor], cuvant_nou); //il bagam in vector
            break;
        }
        cautare_id = cautare_id->next; //trecem la fisierul urmator
    }

    //daca nu am gasit fisierul in vector, afisam NOT FOUND.
    if (ok == 0) {
        fprintf(g, "NOT FOUND\n");
        return;
    }
    //incepem adaugarea cuvantului in trie
    Trie *nod_trie = arbore;
    int contor = cautare_id->nr_cuvinte_cheie - 1;

    //trecem prin toate literele cuvantului nou
    for (int i = 0; i < strlen(cautare_id->cheie[contor]); i++) {

        //facem conversia la 0-26
        int litera = cautare_id->cheie[contor][i] - 97;
        
        //daca dupa litera curenta nu avem litera,o initializam
        if (nod_trie->child[litera] == 0) {
            initializare_nod_trie(&(nod_trie->child[litera]));
            nod_trie->nrfii++; //s-a mai adaugat un fiu la nodul curent
        }
        nod_trie = nod_trie->child[litera]; //trecem la urmatoarea litera
    }
    //acum am ajuns la final,asa ca count devine 1
    nod_trie->count = 1;

    //adaugam referinta in lista
    referinta_nod *ref = (referinta_nod*)malloc(sizeof(referinta_nod));
    ref->referinta_fisier = cautare_id; //aici se afla fisierul

    ref->next = nod_trie->lista_fisier;
    nod_trie->lista_fisier = ref;

    //afisam ca a fost o operatie cu succes
    fprintf(g, "OK\n");
    return;
}

void DELKW(DList *lista, Trie *arbore, char *id_primit, 
    char *cuvant_sters, FILE *g)
{
    if (lista == NULL || arbore == NULL) {
        printf("Eroare la delkw\n");
        return;
    }
    
    node *fisier_gasit = NULL; //daca gasim fisierul in lista,il salvam
    node *fisier_cautat = lista->head;

    int ok = 0; //daca nu gasim id-ul in lista, pastram ok = 0
    int contor_cuvant = 0; //ca sa salvam al catelea din vector este cuvantul

    //verificam daca fisierul este in lista
    for (int i = 0; i < lista->length; i++) {

        //comparam id-urile sa vedem daca am gasit fisierul
        if (strcmp(id_primit, fisier_cautat->id) == 0) {
            ok = 1;
            int gasit = 0; //are rolul de a vedea daca avem cuvantul-cheie

            //acum verificam daca avem cuvantul in fisier
            for (int j = 0; j < fisier_cautat->nr_cuvinte_cheie; j++) {
                //daca am gasit cuvantul, il putem sterge
                if (strcmp(cuvant_sters, fisier_cautat->cheie[j]) == 0) {
                    gasit = 1; //am gasit cuvantul
                    contor_cuvant = j; //AICI DOAR IL SALVAM
                }
            }
            //daca nu am gasit cuvantul in vector,afisam ok
            if (gasit == 0) {
                fprintf(g, "OK\n");
                return;
            }

            fisier_gasit = fisier_cautat;
        }

        fisier_cautat = fisier_cautat->next;
    }

    if (ok == 0) {
        fprintf(g, "NOT FOUND\n");
        return;
    }

    Trie *nod_trie = arbore;

    //acum trecem prin trie sa stergem referinta la fisier
    for (int i = 0; i < strlen(cuvant_sters); i++) {

        int litera = cuvant_sters[i] - 97; //salvam litera in 0-26
        nod_trie = nod_trie->child[litera]; //trecem prin trie pana la final
    }
    
    //luam ref ca sa trecem prin lista si prev ca sa salvam nodul din spate
    referinta_nod *ref = nod_trie->lista_fisier; 
    referinta_nod *prev = NULL; 

    //trecem prin lista pana gasim id-ul fisierului
    while (ref != NULL && 
        strcmp(ref->referinta_fisier->id, fisier_gasit->id) != 0) {

        prev = ref; //prev devine nodul curent
        ref = ref->next; //ref trece la urmatorul
    }

    //daca am gasit referinta, stergem prev din memorie
    if (ref != NULL) {
        if (prev == NULL) {
            nod_trie->lista_fisier = ref->next; //era primul nod
        } else {
            prev->next = ref->next; //era la mijloc
        }
        free(ref); //eliberam memoria
    }

    //daca count e 1,stergem cuvantul din trie
    if (nod_trie->lista_fisier == NULL) {
        stergere_cuvant_trie(arbore, cuvant_sters, 0); //stergem cuvantul
    }

    //acum eliberam cuvantul din vector
    free(fisier_gasit->cheie[contor_cuvant]); 
    fisier_gasit->nr_cuvinte_cheie--; //contorul scade

    //ca sa nu ramana un contor gol,punem cuvintele de dupa cu 1 in spate
    for (int i = contor_cuvant; i < fisier_gasit->nr_cuvinte_cheie; i++) {
        fisier_gasit->cheie[i] = fisier_gasit->cheie[i + 1];
    }

    //daca fisierul mai are cuvinte, doar realocam numarul de cuvinte
    if (fisier_gasit->nr_cuvinte_cheie != 0) {
        fisier_gasit->cheie = (char**)realloc(fisier_gasit->cheie, 
            fisier_gasit->nr_cuvinte_cheie * sizeof(char*));
    }

    //acum daca fisierul nu mai are cuvinte,il stergem cu totul
    if (fisier_gasit->nr_cuvinte_cheie == 0) {
        fisier_gasit->relevanta = 0;
    
        //daca fisierul e singurul din lista, eliberam head si tail
        if (lista->length == 1) {
            lista->head = NULL;
            lista->tail = NULL;
        }

        //daca nu e singurul,verificam daca e primul sau ultimul sau la mijloc
        if (lista->length > 1) {
            //verificam daca e primul
            if (fisier_gasit->prev == NULL) {
                lista->head = fisier_gasit->next; 
                fisier_gasit->next->prev = NULL;
            }

            //verificam daca e ultimul
            if (fisier_gasit->next == NULL) {
                lista->tail = fisier_gasit->prev;
                lista->tail->next = NULL;
            }

            //verificam daca e la mijloc
            if (fisier_gasit->next != NULL && fisier_gasit->prev != NULL) {
                fisier_gasit->prev->next = fisier_gasit->next;
                fisier_gasit->next->prev = fisier_gasit->prev;
            }
        }

        lista->length--; //scade numarul de noduri
    
        free(fisier_gasit->id); // eliberam id-ul
        free(fisier_gasit->cheie); //eliberam vectorul
        free(fisier_gasit);     //eliberam fisierul
    }

    fprintf(g, "OK\n"); //am terminat cu delkw
}

void FIND(DList *lista, Trie *arbore, char *cuvant_primit, FILE *g)
{

    if (lista == NULL || arbore == NULL) {
        return;
    }

    Trie *nod_trie = arbore;

    //trecem prin trie sa vedem daca gasim cuvantul primit
    for (int i = 0; i < strlen(cuvant_primit); i++) {

        //verificam daca nu am ajuns cumva la o litera care nu e child
        if (nod_trie == NULL && i != strlen(cuvant_primit) - 1) {
            fprintf(g, "EMPTY\n");
            return;
        }

        int litera = cuvant_primit[i] - 97;
        nod_trie = nod_trie->child[litera];
    }

    //acum ca am ajuns la ultima litera,verificam daca count e diferit de 0
    if (nod_trie->count == 0) {
        fprintf(g, "EMPTY\n");
        return;
    }

    //luam un vector de cuvinte ca sa stim in ce ordine afisam id-urile
    char **fisiere_id = (char**)malloc(lista->length * sizeof(char*));
    referinta_nod *ref = nod_trie->lista_fisier;
    int contor_vector = 0;

    //trecem prin lista de referinte sa vedem toate fisierele care au cuvantul
    while (ref != NULL) {
        //salvam id-ul in vectorul de cuvinte pentru id
        fisiere_id[contor_vector] = (char*)malloc(sizeof(char) *
            strlen(ref->referinta_fisier->id) + 1); //memorie pentru cuvant

        strcpy(fisiere_id[contor_vector], ref->referinta_fisier->id);
        ref = ref->next;

        contor_vector++; //marim numarul de cuvinte
    }

    //acum sortam vectorul lexicografic cu bubble sort
    for (int i = 0; i < contor_vector; i++) {

        for (int j = i + 1; j < contor_vector; j++) {

            //daca primul sir e mai mare ca al doilea,le interschimbam
            if (strcmp(fisiere_id[i], fisiere_id[j]) > 0) {
                //facem interschimbarea intre id-uri
                char *aux = fisiere_id[i]; //aux tine postul sirului 1
                fisiere_id[i] = fisiere_id[j]; //sirul 1 devine sirul 2
                fisiere_id[j] = aux; //sirul 2 devine sirul 1
            }
        }
    }

    //acum facem afisarea fisierelor
    fprintf(g, "%d", contor_vector);
    
    for (int i = 0; i < contor_vector; i++) {
        fprintf(g, " %s", fisiere_id[i]);
    }
    fprintf(g, "\n"); //pentru urmatoarea functie apelata in viitor

    //dupa ce am facut afisarea,eliberam vectorul de cuvinte pentru id
    //mai intai eliberam fiecare cuvant in parte
    for (int i = 0; i < contor_vector; i++) {
        free(fisiere_id[i]);
    }
    free(fisiere_id); //elibeam tot vectorul acum
}

void TOPK(Trie *arbore, char *cuvant_cautat, int k, FILE *g)
{
    if (arbore == NULL) {
        return;
    }
    Trie *nod_trie = arbore;

    //parcurgem arborele ca sa gasim cuvantul;
    for (int i = 0; i < strlen(cuvant_cautat); i++) {

        int litera = cuvant_cautat[i] - 97;

        //daca nodul e null,nu avem cuvantul
        if (nod_trie->child[litera] == NULL) {
            fprintf(g, "EMPTY\n");
            return;
        }

        nod_trie = nod_trie->child[litera];

    }
    //daca am ajuns la final dar totusi count e 0 sau lista e goala,ne oprim
    if (nod_trie->count == 0 || nod_trie->lista_fisier == NULL) {
        fprintf(g, "EMPTY\n");
        return;
    }

    //daca count nu e 0,incepem crearea si initializarea heapului
    Heap *vector_heap = (Heap*)malloc(sizeof(Heap));

    if (vector_heap == NULL) {
        return;
    }

    vector_heap->nr_fisiere = 0; //initializam numarul de fisiere
    vector_heap->vector_referinte = NULL; //initializare vector de referinte

    referinta_nod *ref = nod_trie->lista_fisier; //folosm ref pentru nr fisiere
    int marime = 0; //contor vector;

    //parcurgem lista de fisiere ca sa vedem cate fisiere avem
    while (ref != NULL) {

        marime++;  
        ref = ref->next;
    }

    //alocam vectorul de referinte ca sa putem baga elementele din ref in el
    vector_heap->vector_referinte = (referinta_nod**)malloc
        (marime * sizeof(referinta_nod*));

    if (vector_heap->vector_referinte == NULL) {
        return;
    }

    //trecem iar prin lista de fisiere ca sa le bagam in vector
    ref = nod_trie->lista_fisier;

    while (ref != NULL) {

        //adaugam toate fisierel in vector
        adaugare_heap(vector_heap, ref);
        ref = ref->next;
    }

    //acum trecem la afisare si verificam daca avem k elemente in vector
    int ok = 0; //pentru a vedea daca folosim k sau nr_fisiere
    if (k <= vector_heap->nr_fisiere) {
        ok = 1; //ne ajung elementele din fisier
    }

    //daca k e mai mare ca numarul de elemente, k devine numarul de elemente
    if (ok == 0) {
        k = vector_heap->nr_fisiere;
    }
    
    //afisam numarul de elemente gasite
    fprintf(g, "%d", k);

    //acum putem parcurge vectorul 
    for (int i = 0; i < k; i++) {
        //afisam primul element din vector
        fprintf(g, " %s", vector_heap->vector_referinte[0]->
            referinta_fisier->id);
        
        //acum inlocuim primul cu ultimul pentru scoaterea primului element
        vector_heap->vector_referinte[0] =
            vector_heap->vector_referinte[vector_heap->nr_fisiere - 1];
        
        vector_heap->nr_fisiere--; //nr de fisiere care ne intereseaza scade

        int index = 0; //cu index stim cand sa ne oprim prin parcurgere
        int oprire = 0;

        //cat timp mai avem copii in vector,il putem parcurge
        while ((2 * index + 1) < vector_heap->nr_fisiere && oprire == 0) {
            int index_stanga = 2 * index + 1;
            int index_dreapta = 2 * index + 2;

            //pentru a salva indexul maxim dintre tata si stanga,dreapta
            int index_max = index;

            /*
            din cauza variabilelor imense,am luat 2 variabile care sa ma ajute
            vizual deoarece am inceput sa ma incurc in propriul cod
            asa ca salvam variabilele ca noduri pentru proprietatile fisierelor
            */

            node *tata = vector_heap->vector_referinte[index_max]
                ->referinta_fisier; //pentru compararea cu copiii

            node *stanga = vector_heap->vector_referinte[index_stanga]
                ->referinta_fisier;

            //comparam tatal cu fisierul stang si vedem daca e mai mic
            if (stanga->relevanta > tata->relevanta) {
                index_max = index_stanga; //inseamna ca cel mai mare e stanga
            }

            //daca relevantele sunt egale,comparam dupa id-uri ca in 
            if (stanga->relevanta == tata->relevanta) {

                if (strcmp(stanga->id, tata->id) < 0) {
                    index_max = index_stanga;
                }
            }

            //daca stanga a fost mai mare,va devenii fisierul "tata"
            tata = vector_heap->vector_referinte[index_max]->referinta_fisier;

            //daca exista si indexul dreapta verificam si fiul drept
            if (index_dreapta < vector_heap->nr_fisiere) {
                node *dreapta = vector_heap->
                    vector_referinte[index_dreapta]->referinta_fisier;

                //comparam tatal cu fisierul dreapta si vedem daca e mai mic
                if (dreapta->relevanta > tata->relevanta) {
                    index_max = index_dreapta; //maxim devine cel din dreapta
                }

                //daca fisierele sunt egale,comparam dupa id
                if (dreapta->relevanta == tata->relevanta) {
                //daca id-ul din dreapta e mai mic lexicografic,are prioritate
                    if (strcmp(dreapta->id, tata->id) < 0) {
                        index_max = index_dreapta;
                    }
                }
            }
            //acum ca avem indexul maxim,putem face interschimbarile
            //daca tatal eeste cel mai mare, atunci oprim interschimbarile
            if (index_max == index) {
                oprire = 1;
            }

            //daca tatal nu este cel mai mare,se schimba cu fiul mai mare
            if (index_max != index) {
                //se face interschimbarea
                referinta_nod *aux = vector_heap->vector_referinte[index];

                vector_heap->vector_referinte[index] =
                    vector_heap->vector_referinte[index_max];

                vector_heap->vector_referinte[index_max] = aux;
                index = index_max; //acum trecem la urmatorul nod pentru schimb
            }
        }
    }

    fprintf(g, "\n");
    free(vector_heap->vector_referinte); //eliberam vectorul de referinte
    free(vector_heap); //acum eliberam heap-ul cu totul
}

void PRINT(DList *lista, Trie *arbore, FILE *g)
{
    if (lista == NULL || arbore == NULL) {
        return;
    }

    //daca nu avem fisiere,afisam empty
    if (lista->length == 0) {
        fprintf(g, "EMPTY\n");
        return;
    }

    //dam start la parcurgerea trie-ului recursiv
    char cuvant[256]; //are rolul de a salva fiecare cuvant gasit
    parcurgere_trie(lista, arbore, cuvant, 0, g);
}

void PREFIX(DList *lista, Trie *arbore, char *prefix, FILE *g) {
    
    if (lista == NULL ||arbore == NULL) {
        return;
    }

    //trecem prin trie sa vedem daca avem prefixul
    Trie *nod_trie = arbore;

    for (int i = 0; i < strlen(prefix); i++) {
        int litera = prefix[i] - 97; //convertim litera din ascii in 0-26

        //daca nu avem prefixul in trie, afisam EMPTY
        if (nod_trie->child[litera] == NULL) {
            fprintf(g, "EMPTY\n");
            return;
        }

        nod_trie = nod_trie->child[litera]; //trecem la nodul urmator;
    }

    //salvam in vectorul de fisiere, fisierele cu prefixul primit
    char **fisiere_prefix = (char**)malloc(lista->length * sizeof(char*));
    int contor = 0; //salvam cate cuvinte am gasit cu prefixul primit
    
    //apelam functia recursiva adaugare_fisier_prefix
    adaugare_fisier_prefix(nod_trie, fisiere_prefix, &contor);
    
    //daca nu am gasit nimic,afisam empty
    if (contor == 0) {
        fprintf(g, "EMPTY\n");
        return;
    }
    
    //daca am gasit,le sortam lexicografic prin bubblesort
    for (int i = 0; i < contor; i++) {

        for (int j = i + 1; j < contor; j++) {
            //daca primul sir e mai mare ca al doilea,le interschimbam
            if (strcmp(fisiere_prefix[i], fisiere_prefix[j]) > 0) {

                char *aux = fisiere_prefix[i];
                fisiere_prefix[i] = fisiere_prefix[j];
                fisiere_prefix[j] = aux;
            }
        }
    }
    
    //in final, afisam toate elementele din vectorul de fisiere cu prefix
    fprintf(g, "%d", contor); //mai intai afisam cate fisiere avem

    for (int i = 0; i < contor; i++) {

        fprintf(g, " %s", fisiere_prefix[i]); 
        free(fisiere_prefix[i]); //eliberam memoria sirului dupa ce l-am afisat
    }

    free(fisiere_prefix); //eliberam vectorul cu totul
    fprintf(g, "\n");
}

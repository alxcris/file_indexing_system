#ifndef STRUCTURES
#define STRUCTURES


typedef struct node {
    struct node *next, *prev;
    int relevanta;
    int nr_cuvinte_cheie;
    char *id;
    char **cheie;
} node;

typedef struct referinta_nod {
    node *referinta_fisier; //pointer la fisier
    struct referinta_nod *next;
} referinta_nod;

typedef struct DList {
    node *head;
    node *tail;
    int length;
} DList;

typedef struct Trie{
    int count, nrfii;
    struct Trie* child[26];
    referinta_nod *lista_fisier;
} Trie;

typedef struct Heap{
    referinta_nod **vector_referinte;
    int nr_fisiere; //cate fisiere are vectorul in el
} Heap;


void initializare_lista(DList **lista);
void initializare_nod_trie(Trie **nod_trie);

int adaugare_fisier(DList *lista, int relevanta_primita, char *identificator, int nr_cuvinte, char **vector_cuvant);
int stergere_cuvant_trie(Trie *nod_curent, char *de_sters, int nivel);

void parcurgere_trie(DList *lista, Trie *nod_arbore, char *cuvant, int nivel, FILE *g);
void adaugare_heap(Heap *vector_heap, referinta_nod *ref);
void adaugare_fisier_prefix(Trie *nod, char **cuvinte_fisier, int *contor);

int ADD(DList *lista, Trie *arbore, int relevanta_primita, char *identificator, int nr_cuvinte, char **vector_cuvant, FILE *g);
int DEL(DList *lista, Trie *arbore, char *id_primit, FILE *g);

void ADDKW(DList *lista, Trie *arbore, char *id_primit, char *cuvant_nou, FILE *g);
void DELKW(DList *lista, Trie *arbore, char *id_primit, char *cuvant_sters, FILE *g);
void FIND(DList *lista, Trie *arbore, char *cuvant_primit, FILE *g);

void TOPK(Trie *arbore, char *cuvant_cautat, int k, FILE *g);
void PRINT(DList *lista, Trie *arbore, FILE *g);
void PREFIX(DList *lista, Trie *arbore, char *prefix, FILE *g);


#endif
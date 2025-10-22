#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIM 30

/*albero binario in ordine alfabetico*/
typedef struct nodo_ricetta {
    char nome_ricetta[DIM];
    int peso_tot;
    struct nodo_ingrediente *ingr;
    struct nodo_ricetta *father;
    struct nodo_ricetta *sonr;
    struct nodo_ricetta *sonl;
} nodo_ricetta;

/*lista in ordine alfabetico*/
typedef struct nodo_ingrediente {
    char nome_ingrediente[DIM];
    int quantita;
    struct nodo_ingrediente *next;
} nodo_ingrediente;

/*lista in ordine alfabetico*/
typedef struct nodo_lotto {
    char nome_ingrediente[DIM];
    long long unsigned int quantita_tot;
    struct nodo_scorta *scorte;
    struct nodo_lotto *next;
} nodo_lotto;

/*lista in ordine cronologico per scadenza*/
typedef struct nodo_scorta {
    int scadenza;
    int quantita;
    struct nodo_scorta *next;
} nodo_scorta;

/*lista in ordine cronologico*/
typedef struct nodo_ordine {
    int tempo_ord;
    int quantita;
    int peso_ordine;
    char nome[DIM];
    struct nodo_ingrediente *ingr;
    struct nodo_ordine *next;
} nodo_ordine;

typedef nodo_ricetta *ptr_ricetta;
typedef nodo_ingrediente *ptr_ingrediente;
typedef nodo_lotto *ptr_lotto;
typedef nodo_scorta *ptr_scorta;
typedef nodo_ordine *ptr_ordine;

ptr_ricetta aggiungi_ricetta(char nome[DIM], ptr_ricetta ricettario, char *nuovo_comando);
void stampa_ricette(ptr_ricetta ricettario);
ptr_ricetta distruggi_ricettario(ptr_ricetta ricettario);
ptr_ricetta ricerca_ricetta(char nome[DIM], ptr_ricetta ricettario);
ptr_ricetta rimuovi_ricetta(char nome[DIM], ptr_ricetta ricettario, ptr_ordine pronti, ptr_ordine attesa);
ptr_ricetta ricetta_successiva(ptr_ricetta nodo);
ptr_ricetta ricetta_minima(ptr_ricetta nodo);
ptr_ingrediente aggiungi_ingrediente(char nome[DIM], int grammi, ptr_ingrediente lista);
ptr_ingrediente distruggi_ingredienti(ptr_ingrediente lista);
ptr_lotto aggiungi_scorta(char nome[DIM], int grammi, int scadenza, int tempo, ptr_lotto magazzino);
void stampa_magazzino(ptr_lotto magazzino);
ptr_lotto distruggi_magazzino(ptr_lotto magazzino);
ptr_scorta distruggi_scorta(ptr_scorta lista);
ptr_lotto controlla_scadenze(int tempo, ptr_lotto magazzino);
int possibile_ordine(ptr_ingrediente ricetta, int numero, ptr_lotto magazzino);
ptr_lotto modifica_magazzino(ptr_ingrediente ricetta, int numero, ptr_lotto magazzino);
ptr_ordine aggiungi_ordine(ptr_ricetta ricetta, int numero, int tempo, ptr_ordine *ultimo, ptr_ordine lista);
void stampa_ordini(ptr_ordine lista);
ptr_ordine distruggi_ordini(ptr_ordine lista);
int ricetta_in_ordini(char nome[DIM], ptr_ordine ordini);
ptr_ordine sposta_ordine(ptr_ordine nuovo, ptr_ordine *ultimo, ptr_ordine lista);
void ordina_ordini(ptr_ordine *lista, int max, int lunghezza);
void counting_sort(ptr_ordine *a, ptr_ordine *b, int max, int lunghezza);

int main() {
    int tempo, periodo, capienza, risultato_lettura, letto, non_leggere, grammi, scadenza, stop, lunghezza, i, max;
    char comando[DIM], nome[DIM];
    ptr_ricetta ricettario, tmpr;
    ptr_lotto magazzino;
    ptr_ordine attesa, pronti, ultimo_attesa, ultimo_pronti, prec, tmpo, tmpo1, *stampa, spedizione;
    
    ricettario = NULL;
    magazzino = NULL;
    tmpr = NULL;
    pronti = NULL;
    attesa = NULL;
    ultimo_attesa = NULL;
    ultimo_pronti = NULL;
    spedizione = NULL;
    stampa = NULL;
    tempo = 0;
    periodo = 0;
    capienza = 0;
    letto = 0;
    non_leggere = 0;
    grammi = 0;
    scadenza = 0;
    stop = 0;
    lunghezza = 0;
    max = 0;

    risultato_lettura = scanf("%d %d", &periodo, &capienza);
    risultato_lettura = scanf("%s", comando);
    while(risultato_lettura > 0) {
        letto = 0;
        non_leggere = 0;

        if(tempo != 0 && tempo % periodo == 0) {
            if(pronti != NULL) {
                lunghezza = 1;
                if(capienza < pronti->peso_ordine) {
                    spedizione = NULL;
                } else {
                    grammi = pronti->peso_ordine;
                    stop = 0;
                    prec = NULL;
                    spedizione = pronti;
                    tmpo = pronti->next;
                    max = pronti->peso_ordine;
                    while(tmpo != NULL && stop == 0) {
                        if(capienza >= grammi + tmpo->peso_ordine) {
                            grammi = grammi + tmpo->peso_ordine;
                            if(max < tmpo->peso_ordine) {
                                max = tmpo->peso_ordine;
                            }
                            prec = tmpo;
                            tmpo = tmpo->next;
                            lunghezza++;
                        } else {
                            stop = 1;
                        }
                    }
                    if(prec != NULL) {
                        prec->next = NULL;
                    } else {
                        spedizione->next = NULL;
                    }
                    pronti = tmpo;
                }
                
                if(spedizione != NULL) {
                    stampa = malloc(sizeof(ptr_ordine) * lunghezza);
                    if(!stampa) {
                        return 0;
                    }
                    tmpo = spedizione;
                    for(i = 0; i < lunghezza; i++) {
                        stampa[i] = tmpo;
                        tmpo = tmpo->next;
                    }
                    ordina_ordini(stampa, max, lunghezza);
                
                    spedizione = distruggi_ordini(spedizione);
                } else {
                    printf("camioncino vuoto\n");
                }
            } else {
                printf("camioncino vuoto\n");
            }
        }

        if(strcmp(comando, "aggiungi_ricetta") == 0) {
            //printf("siamo al tempo %d   ", tempo);
            risultato_lettura = scanf("%s", nome);
            letto = 1;
            ricettario = aggiungi_ricetta(nome, ricettario, comando);
            non_leggere = 1;
            if(strcmp(comando, "fine") == 0) {
                risultato_lettura = -1;
            }
          
            /*printf("ricettario aggiornato\n");
            stampa_ricette(ricettario);
            printf("\n");*/
        }

        if(letto == 0 && strcmp(comando, "rimuovi_ricetta") == 0) {
            //printf("siamo al tempo %d   ", tempo);
            risultato_lettura = scanf("%s", nome);
            letto = 1;
            ricettario = rimuovi_ricetta(nome, ricettario, pronti, attesa);
           
            /*printf("ricettario aggiornato\n");
            stampa_ricette(ricettario);
            printf("\n");*/
        }

        if(letto == 0 && strcmp(comando, "rifornimento") == 0) {
            letto = 1;
            stop = 0;
            //printf("siamo al tempo %d   ", tempo);
            printf("rifornito\n");

            magazzino = controlla_scadenze(tempo, magazzino);
            
            do {
                risultato_lettura = scanf("%s", nome);

                if( (strcmp(nome, "aggiungi_ricetta") != 0) && (strcmp(nome, "rimuovi_ricetta") != 0 ) && (strcmp(nome, "rifornimento") != 0) && (strcmp(nome, "ordine") != 0 ) && risultato_lettura > 0 ) {
                    risultato_lettura = scanf("%d", &grammi);
                    risultato_lettura = scanf("%d", &scadenza);
                    magazzino = aggiungi_scorta(nome, grammi, scadenza, tempo, magazzino);
                } else {

                    if( risultato_lettura > 0 ) {
                        strcpy(comando, nome);
                    }
                    
                    non_leggere = 1;
                    stop = 1;
                }

            } while(stop == 0);
            
            /*printf("magazzino aggiornato:\n");
            stampa_magazzino(magazzino);
            printf("\n");*/
            tmpo = attesa;
            prec = NULL;
            stop = 0;
            while(tmpo != NULL) {
                stop = possibile_ordine(tmpo->ingr, tmpo->quantita, magazzino);
           
                if(stop == 1) {
            
                    magazzino = modifica_magazzino(tmpo->ingr, tmpo->quantita, magazzino);
                   
                    tmpo1= tmpo;
                    tmpo = tmpo->next;
                    if(tmpo1 == ultimo_attesa) {
                        ultimo_attesa = prec;
                    }
                    if(prec == NULL) {
                        attesa = tmpo;
                    } else {
                        prec->next = tmpo;
                    }
                    pronti = sposta_ordine(tmpo1, &ultimo_pronti, pronti);
                } else {
                  
                    prec = tmpo;
                    tmpo = tmpo->next;
                }
            }
            /*printf("lista attesa:\n");
            stampa_ordini(attesa);
            printf("\n");
            printf("lista pronti:\n");
            stampa_ordini(pronti);
            printf("\n");
            printf("magazzino aggiornato:\n");
            stampa_magazzino(magazzino);
            printf("\n");*/
        }

        if(letto == 0 && strcmp(comando, "ordine") == 0) {
            letto = 1;
            risultato_lettura = scanf("%s %d", nome, &grammi);
            //printf("siamo al tempo %d   ", tempo);

            magazzino = controlla_scadenze(tempo, magazzino);

            tmpr = ricerca_ricetta(nome, ricettario);

            if(tmpr == NULL) {
                printf("rifiutato\n");
            } else {
                printf("accettato\n");
                stop = possibile_ordine(tmpr->ingr, grammi, magazzino);
                /*if(stop == 1) {
                    printf("ricetta %s\n", tmpr->nome_ricetta);
                    printf("possibile\n");
                } else {
                    printf("ricetta %s\n", tmpr->nome_ricetta);
                    printf("mancano ingredienti\n");
                }*/
                if(stop == 1) {
                    magazzino = modifica_magazzino(tmpr->ingr, grammi, magazzino);
                    pronti = aggiungi_ordine(tmpr, grammi, tempo, &ultimo_pronti, pronti);
                } else {
                    attesa = aggiungi_ordine(tmpr, grammi, tempo, &ultimo_attesa, attesa);
                }
            }
            /*printf("lista attesa:\n");
            stampa_ordini(attesa);
            printf("\n");
            printf("lista pronti:\n");
            stampa_ordini(pronti);
            printf("\n");
            printf("magazzino aggiornato:\n");
            stampa_magazzino(magazzino);
            printf("\n");*/
        }
        if(non_leggere == 0) {
            risultato_lettura = scanf("%s", comando);
        }
        tempo++;
    }

    if(tempo != 0 && tempo % periodo == 0) {
        if(pronti != NULL) {
            lunghezza = 1;
            if(capienza < pronti->peso_ordine) {
                spedizione = NULL;
            } else {
                grammi = pronti->peso_ordine;
                stop = 0;
                prec = NULL;
                spedizione = pronti;
                max = pronti->peso_ordine;
                tmpo = pronti->next;
                while(tmpo != NULL && stop == 0) {
                    if(capienza >= grammi + tmpo->peso_ordine) {
                        grammi = grammi + tmpo->peso_ordine;
                        if(max < tmpo->peso_ordine) {
                            max = tmpo->peso_ordine;
                        }
                        prec = tmpo;
                        tmpo = tmpo->next;
                        lunghezza++;
                    } else {
                        stop = 1;
                    }
                }
                if(prec != NULL) {
                    prec->next = NULL;
                } else {
                    spedizione->next = NULL;
                }
                pronti = tmpo;
            }
            
            if(spedizione != NULL) {
                stampa = malloc(sizeof(ptr_ordine) * lunghezza);
                if(!stampa) {
                    return 0;
                }
                tmpo = spedizione;
                for(i = 0; i < lunghezza; i++) {
                    stampa[i] = tmpo;
                    tmpo = tmpo->next;
                }
                ordina_ordini(stampa, max, lunghezza);
            
                spedizione = distruggi_ordini(spedizione);
            } else {
                printf("camioncino vuoto\n");
            }
        } else {
            printf("camioncino vuoto\n");
        }
    }

    attesa = distruggi_ordini(attesa);
    pronti = distruggi_ordini(pronti);
    ricettario = distruggi_ricettario(ricettario);
    magazzino = distruggi_magazzino(magazzino);
    return 0;
}

ptr_ricetta aggiungi_ricetta(char nome[DIM], ptr_ricetta ricettario, char *nuovo_comando) {
    ptr_ricetta nuovo, x, y, esiste;
    char ingrediente[DIM];
    int quantita, ris;

    esiste = ricerca_ricetta(nome, ricettario);
    quantita = 0;
    ris = 0;

    if(esiste != NULL) {
        printf("ignorato\n");
        ris = scanf("%s", ingrediente);
        while(ris > 0){ 
            if(strcmp(ingrediente, "aggiungi_ricetta") == 0 || strcmp(ingrediente, "rimuovi_ricetta") == 0 || strcmp(ingrediente, "rifornimento") == 0 || strcmp(ingrediente, "ordine") == 0) {
                strcpy(nuovo_comando, ingrediente);
                return ricettario;
            } else {
                ris = scanf("%d", &quantita);
                ris = scanf("%s", ingrediente);
            }
        }
        strcpy(nuovo_comando, "fine");
        return ricettario;
    }
    printf("aggiunta\n");
    nuovo = malloc(sizeof(nodo_ricetta));
    
    if(!nuovo) {
        return NULL;
    }

    strcpy(nuovo->nome_ricetta, nome);
    nuovo->father = NULL;
    nuovo->sonl = NULL;
    nuovo->sonr = NULL;
    nuovo->peso_tot = 0;
    nuovo->ingr = NULL;
    
    y = NULL;
    x = ricettario;

    while(x != NULL) {
        y = x;
        if(strcmp(nuovo->nome_ricetta, x->nome_ricetta) < 0) {
            x = x->sonl;
        } else {
            x = x->sonr;
        }
    }

    nuovo->father = y;

    if(y == NULL) {
        ricettario = nuovo;
    } else {
        if(strcmp(nuovo->nome_ricetta, y->nome_ricetta) < 0) {
            y->sonl = nuovo;
        } else {
            y->sonr = nuovo;
        }
    }
    ris = scanf("%s", ingrediente);
    while(ris > 0){ 
        if(strcmp(ingrediente, "aggiungi_ricetta") == 0 || strcmp(ingrediente, "rimuovi_ricetta") == 0 || strcmp(ingrediente, "rifornimento") == 0 || strcmp(ingrediente, "ordine") == 0) {
            strcpy(nuovo_comando, ingrediente);
            return ricettario;
        } else {
            ris = scanf("%d", &quantita);
            nuovo->peso_tot = nuovo->peso_tot + quantita;
            nuovo->ingr = aggiungi_ingrediente(ingrediente, quantita, nuovo->ingr);
            ris = scanf("%s", ingrediente);
        }
    }
    strcpy(nuovo_comando, "fine");
    return ricettario;
}

void stampa_ricette(ptr_ricetta ricettario) {
    ptr_ricetta tmp;
    //ptr_ingrediente tmpi;
    
    tmp = ricettario;
    if(tmp != NULL) {
        if(tmp->sonl != NULL) {
            stampa_ricette(tmp->sonl);
        }
        printf("%s di peso %d\n", tmp->nome_ricetta, tmp->peso_tot);
        /*tmpi = tmp->ingr;
        printf("ingredienti ricetta:\n");
        while(tmpi != NULL) {
            printf("%s %d\n", tmpi->nome_ingrediente, tmpi->quantita);
            tmpi = tmpi->next;
        }*/
        if(tmp->sonr != NULL) {
            stampa_ricette(tmp->sonr);
        }
    }
}

ptr_ricetta distruggi_ricettario(ptr_ricetta ricettario) {
    ptr_ricetta tmp;

    tmp = ricettario;

    if(tmp->sonl != NULL) {
        return distruggi_ricettario(tmp->sonl);
    }
    if(tmp->sonr != NULL) {
        return distruggi_ricettario(tmp->sonr);
    }
    tmp->ingr = distruggi_ingredienti(tmp->ingr);
    free(tmp);
    return NULL;
}

ptr_ricetta ricerca_ricetta(char nome[DIM], ptr_ricetta ricettario) {
    ptr_ricetta x;

    x = ricettario;

    if(x == NULL || strcmp(nome, x->nome_ricetta) == 0) {
        return x;
    }

    if(strcmp(nome, x->nome_ricetta) < 0) {
        return ricerca_ricetta(nome, x->sonl);
    } else {
        return ricerca_ricetta(nome, x->sonr);
    }
}

ptr_ricetta rimuovi_ricetta(char nome[DIM], ptr_ricetta ricettario, ptr_ordine pronti, ptr_ordine attesa) {
    ptr_ricetta y, x, z;

    z = ricerca_ricetta(nome, ricettario);

    if(z == NULL) {
        printf("non presente\n");
        return ricettario;
    }

    if(ricetta_in_ordini(z->nome_ricetta, pronti) == 1 || ricetta_in_ordini(z->nome_ricetta, attesa) == 1) {
        printf("ordini in sospeso\n");
        return ricettario;
    }

    y = NULL;
    x = NULL;

    if(z->sonl == NULL || z->sonr == NULL) {
        y = z;
    } else {
        y = ricetta_successiva(z);
    }

    if(y->sonl != NULL) {
        x = y->sonl;
    } else {
        x = y->sonr;
    }

    if(x != NULL) {
        x->father = y->father;
    }

    if(y->father == NULL) {
        ricettario = x;
    } else {
        if(y == y->father->sonl) {
            y->father->sonl = x;
        } else {
            y->father->sonr = x;
        }
    }
    if(y != z) {
        strcpy(z->nome_ricetta, y->nome_ricetta);
        z->peso_tot = y->peso_tot;
        z->ingr = distruggi_ingredienti(z->ingr);
        z->ingr = y->ingr;
    } else {
        y->ingr = distruggi_ingredienti(y->ingr);
    }
    free(y);
    printf("rimossa\n");
    return ricettario;
}


ptr_ricetta ricetta_successiva(ptr_ricetta nodo) {
    ptr_ricetta y;

    y = NULL;

    if(nodo->sonr != NULL) {
        return ricetta_minima(nodo->sonr);
    }
    
    y = nodo->father;

    while(y != NULL && nodo == y->sonr) {
        nodo = y;
        y = y->father;
    }
    return y;
}

/*trova il minimo nei sottoalberi del nodo dato*/
ptr_ricetta ricetta_minima(ptr_ricetta nodo) {
    while(nodo->sonl != NULL) {
        nodo = nodo->sonl;
    }
    return nodo;
}

ptr_ingrediente aggiungi_ingrediente(char nome[DIM], int grammi, ptr_ingrediente lista) {
  ptr_ingrediente tmp, nuovo, precedente;

    nuovo = malloc(sizeof(nodo_ingrediente));

    if( !nuovo ) {
        return NULL;
    } 

    strcpy(nuovo->nome_ingrediente, nome);
    nuovo->quantita = grammi;
    nuovo->next = NULL;

    tmp = lista;
    precedente = NULL;

    while(tmp != NULL) {
        if(strcmp(nuovo->nome_ingrediente, tmp->nome_ingrediente) < 0) {
            nuovo->next = tmp;

            if(precedente == NULL) {
                lista = nuovo;
            } else {
                precedente->next = nuovo;
            }

            return lista;;
        }

        precedente = tmp;
        tmp = tmp->next;
    }

    nuovo->next = tmp;

    if(precedente == NULL) {
        lista = nuovo;
    } else {
        precedente->next = nuovo;
    }

    return lista;
}

ptr_ingrediente distruggi_ingredienti(ptr_ingrediente lista) {
    ptr_ingrediente tmp;
    tmp = lista;
    while(lista != NULL) {
        tmp = lista;
        //printf("delloco ingrediente %s\n", lista->nome_ingrediente);
        lista = lista->next;
        free(tmp);
    }
    return NULL;
}

ptr_lotto aggiungi_scorta(char nome[DIM], int grammi, int scadenza, int tempo, ptr_lotto magazzino) {
    ptr_lotto tmp, nuovo, precedente;
    ptr_scorta nuovos, tmps, precedentes;
    tmp = magazzino;
    precedente = NULL;
    tmps = NULL;
    precedentes = NULL;

    if(scadenza <= tempo) {
        return magazzino;
    }

    while(tmp != NULL) {
        //lotto esiste
        if(strcmp(nome, tmp->nome_ingrediente) == 0) {
            nuovos = malloc(sizeof(nodo_scorta));

            if(!nuovos) {
                return NULL;
            }

            nuovos->next = NULL;
            nuovos->quantita = grammi;
            nuovos->scadenza = scadenza;
            tmp->quantita_tot = tmp->quantita_tot + grammi;

            tmps = tmp->scorte;
            precedentes = NULL;

            while(tmps != NULL) {
                if(nuovos->scadenza < tmps->scadenza) {
                    nuovos->next = tmps;
                    if(precedentes == NULL) {
                        tmp->scorte = nuovos;
                    } else {
                        precedentes->next = nuovos;
                    }
                    return magazzino;
                } else {
                    precedentes = tmps;
                    tmps = tmps->next;
                }
            } 
            precedentes->next = nuovos;
            return magazzino;
        }

        //lotto non esiste
        if(strcmp(nome, tmp->nome_ingrediente) < 0) {
            nuovo = malloc(sizeof(nodo_lotto));

            if(!nuovo) {
                return NULL;
            }

            strcpy(nuovo->nome_ingrediente, nome);
            nuovo->quantita_tot = grammi;
            nuovo->next = tmp;
            nuovo->scorte = malloc(sizeof(nodo_scorta));

            if(!nuovo->scorte) {
                return NULL;
            }

            nuovo->scorte->quantita = grammi;
            nuovo->scorte->scadenza = scadenza;
            nuovo->scorte->next = NULL;

            if(precedente == NULL) {
                magazzino = nuovo;
            } else {
                precedente->next = nuovo;
            }
            return  magazzino;
        }
        precedente = tmp;
        tmp = tmp->next;
    } 

    nuovo = malloc(sizeof(nodo_lotto));

    if(!nuovo) {
        return NULL;
    }

    strcpy(nuovo->nome_ingrediente, nome);
    nuovo->quantita_tot = grammi;
    nuovo->next = NULL;
    nuovo->scorte = malloc(sizeof(nodo_scorta));

    if(!nuovo->scorte) {
        return NULL;
    }

    nuovo->scorte->quantita = grammi;
    nuovo->scorte->scadenza = scadenza;
    nuovo->scorte->next = NULL;
    
    if(precedente == NULL) {
        magazzino = nuovo;
    } else {
        precedente->next = nuovo;
    }
    return magazzino;    
}

/*funziona*/
ptr_lotto modifica_magazzino(ptr_ingrediente ricetta, int numero,  ptr_lotto magazzino) {
    ptr_lotto elimina, tmpm, precedente;
    ptr_ingrediente tmpi;
    ptr_scorta tmps;
    int esci1;
    int grammi;
    elimina = NULL;
    precedente = NULL;
    tmpm = magazzino;
    tmpi = ricetta;
    tmps = NULL;
    esci1 = 0;
    grammi = 0;

    while (tmpm != NULL) {
        if(strcmp(tmpi->nome_ingrediente, tmpm->nome_ingrediente) == 0) {
            grammi = tmpi->quantita * numero;
            tmpm->quantita_tot = tmpm->quantita_tot - grammi;
            esci1 = 0;

            while(esci1 == 0 && tmpm->scorte != NULL) {
                if(tmpm->scorte->quantita > grammi) {
                    tmpm->scorte->quantita = tmpm->scorte->quantita - grammi;
                    esci1 = 1;
                }
                if(esci1 == 0 && tmpm->scorte->quantita == grammi) {
                    tmps = tmpm->scorte;
                    tmpm->scorte = tmpm->scorte->next;
                    free(tmps);
                    esci1 = 1;
                }
                if(esci1 == 0 && tmpm->scorte->quantita < grammi) {
                    grammi = grammi - tmpm->scorte->quantita;
                    tmps = tmpm->scorte;
                    tmpm->scorte = tmpm->scorte->next;
                    free(tmps);
                }
            } 

            if(tmpm->scorte == NULL) {
                elimina = tmpm;
                tmpm = tmpm->next;
                if(precedente == NULL) {
                    magazzino = tmpm;
                } else {
                    precedente->next = tmpm;
                }
                free(elimina);
            } else {
                precedente = tmpm;
                tmpm = tmpm->next;
            }
            tmpi = tmpi->next;
            if(tmpi == NULL) {
                return magazzino;
            }
        } else {
            precedente = tmpm;
            tmpm = tmpm->next;
        }
    } 
    return magazzino;
}

void stampa_magazzino(ptr_lotto magazzino) {
    ptr_lotto tmp;
    ptr_scorta tmps;

    tmp= magazzino;
    tmps = NULL;

    while(tmp != NULL) {
        printf("ingrediente %s di peso %llu\n", tmp->nome_ingrediente, tmp->quantita_tot);
        tmps = tmp->scorte;
        while(tmps != NULL) {
            printf("scorta di quantita %d e scadenza %d\n", tmps->quantita, tmps->scadenza);
            tmps = tmps->next;
        } 
        tmp = tmp->next;
    }
}

/*funziona*/
ptr_scorta distruggi_scorta(ptr_scorta lista) {
    ptr_scorta tmp;
    tmp = NULL;
    while(lista != NULL) {
        tmp = lista;
        lista = lista->next;
        free(tmp);
    }

    return NULL;
}

/*funziona*/
ptr_lotto distruggi_magazzino(ptr_lotto magazzino) {
    ptr_lotto tmp;
    tmp = NULL;
    while(magazzino != NULL) {
        tmp = magazzino;
        //printf("dealloco magazzino %s\n", magazzino->nome_ingrediente);
        tmp->scorte = distruggi_scorta(tmp->scorte);
        magazzino = magazzino->next;
        free(tmp);
    }
    return NULL;
}

int ricetta_in_ordini(char nome[DIM], ptr_ordine ordini) {
    ptr_ordine tmp;

    tmp = ordini;

    while(tmp != NULL) {
        if(strcmp(nome, tmp->nome) == 0) {
            return 1;
        }
        tmp = tmp->next;
    }

    return 0;
}

/*funziona*/
int possibile_ordine(ptr_ingrediente ricetta, int numero, ptr_lotto magazzino) {
    ptr_ingrediente tmp;
    int necessari;
    ptr_lotto tmpm;

    tmp = ricetta;
    tmpm = magazzino;
    necessari = 0;

    while(tmpm != NULL) {
        if(strcmp(tmpm->nome_ingrediente, tmp->nome_ingrediente) == 0) {
            necessari = tmp->quantita * numero;
            if(tmpm->quantita_tot < necessari) {
                return 0;
            } 
            tmp = tmp->next;
            if(tmp == NULL) {
                return 1;
            }
        } else {
            if(strcmp(tmpm->nome_ingrediente, tmp->nome_ingrediente) > 0) {
                return 0;
            }
            tmpm = tmpm->next;
        }
    }

    return 0;
}

/*funziona*/
ptr_lotto controlla_scadenze(int tempo, ptr_lotto magazzino) {
    ptr_lotto tmp, elimina, prec;
    ptr_scorta tmps;
    int esci;
    
    esci = 0;
    tmp = magazzino;
    prec = NULL;
    tmps = NULL;
    elimina = NULL;

    while(tmp != NULL) {
        esci = 0;
        while(tmp->scorte != NULL && esci == 0) {
            if(tmp->scorte->scadenza > tempo) {
                esci = 1;
            } else {
                tmps = tmp->scorte;
                tmp->quantita_tot = tmp->quantita_tot - tmp->scorte->quantita;
                tmp->scorte = tmp->scorte->next;
                free(tmps);
            }
        }
        if(tmp->scorte == NULL) {
            elimina = tmp;
            tmp = tmp->next;
            if(prec == NULL) {
                magazzino = tmp;
            } else {
                prec->next = tmp;
            }
            free(elimina);
        } else {
            prec = tmp;
            tmp = tmp->next;
        }
    }
    return magazzino;
}

ptr_ordine aggiungi_ordine(ptr_ricetta ricetta, int numero, int tempo, ptr_ordine *ultimo, ptr_ordine lista) {
    ptr_ordine nuovo;

    nuovo = malloc(sizeof(nodo_ordine));

    if(!nuovo) {
        return NULL;
    }

    nuovo->ingr = ricetta->ingr;
    strcpy(nuovo->nome, ricetta->nome_ricetta);
    nuovo->quantita = numero;
    nuovo->peso_ordine = ricetta->peso_tot * numero;
    nuovo->tempo_ord = tempo;
    nuovo->next = NULL;

    if(lista == NULL) {
        lista = nuovo;
        (*ultimo) = nuovo;
    } else {
        (*ultimo)->next = nuovo;
        (*ultimo) = (*ultimo)->next;
    }

    return lista;

}

void stampa_ordini(ptr_ordine lista) {
    ptr_ordine tmp;

    tmp = lista;

    while(tmp != NULL) {
        printf("%d %s %d\n", tmp->tempo_ord, tmp->nome, tmp->quantita);
        tmp = tmp->next;
    }
}

ptr_ordine distruggi_ordini(ptr_ordine lista) {
    ptr_ordine tmp;

    while(lista != NULL) {
        tmp = lista;
        lista = lista->next;
        free(tmp);
    }

    return NULL;
}

ptr_ordine sposta_ordine(ptr_ordine nuovo, ptr_ordine *ultimo, ptr_ordine lista) {
    ptr_ordine tmp, precedente;

    nuovo->next = NULL;
    tmp = lista;
    precedente = NULL;

    while(tmp != NULL) {
        if(nuovo->tempo_ord < tmp->tempo_ord) {
            nuovo->next = tmp;

            if(precedente == NULL) {
                lista = nuovo;
            } else {
                precedente->next = nuovo;
            }

            return lista;
        }
        precedente = tmp;
        tmp = tmp->next;
    }
    
    nuovo->next = tmp;

    if(precedente == NULL) {
        lista = nuovo;
    } else {
        precedente->next = nuovo;
    }

    if(nuovo->next == NULL) {
        (*ultimo) = nuovo;
    }
    return lista;
}

/*counting sort*/
void ordina_ordini(ptr_ordine *lista, int max, int lunghezza) {
    int i;
    ptr_ordine *ris;
    ris = malloc(sizeof(ptr_ordine) * lunghezza);
    counting_sort(lista, ris, max, lunghezza);
    for(i = 0; i < lunghezza; i++) {
        printf("%d %s %d\n", ris[i]->tempo_ord, ris[i]->nome, ris[i]->quantita);
    }
    /*for(i = 0; i < lunghezza; i++) {
        printf("%d %s %d\n", lista[i]->tempo_ord, lista[i]->ric->nome_ricetta, lista[i]->quantita);
    }*/
    free(lista);
    free(ris);
}

void counting_sort(ptr_ordine *a, ptr_ordine *b, int max, int lunghezza) {
    int i;
    int *c;

    i = 0;

    c = malloc(sizeof(int) * (max + 1));

    for(i = 0; i < max + 1; i++) {
        c[i] = 0;
    }

    for(i = 0; i < lunghezza; i++) {
        c[a[i]->peso_ordine] = c[a[i]->peso_ordine] + 1;
    }

    for(i = max - 1; i >= 0; i--) {
        c[i] = c[i] + c[i + 1];
    }

    for(i = lunghezza - 1; i >= 0; i--) {
        b[c[a[i]->peso_ordine] - 1] = a[i];
        c[a[i]->peso_ordine] = c[a[i]->peso_ordine] - 1;
    }
    free(c);
}
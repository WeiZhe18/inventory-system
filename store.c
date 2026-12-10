#include <stdio.h>
#include <stdlib.h>
#include "store.h"
#include <string.h>

Product *productHead = NULL;
Product *productTail = NULL;

Cart *cartHead = NULL;
Cart *cartTail = NULL;

Promotion promo = {0};

int revenue = 0;
int cogs = 0;
int giftCost = 0;

Product *findProduct(char *pid){
    Product *cur = productHead;
    while(cur != NULL){
        if(strcmp(cur->pid, pid) == 0){
            return cur;
        }
        cur = cur->next;
    }
    
    return NULL;
} 

int nextBatchID = 1;

Product *createProduct(char *pid, char *name){
    Product *p = malloc(sizeof(Product));
    if(p == NULL){
        return NULL;
    }

    p->batchHead = NULL;
    p->batchTail = NULL;
    p->next = NULL;

    strcpy(p->pid, pid);
    strcpy(p->name, name);
    p->price = -1;

    return p;
}

void addProduct(Product *p){
    if(productHead == NULL){
        productHead = p;
        productTail = p;

        return;
    }
    
    if(strcmp(p->pid, productHead->pid) < 0){
        p->next = productHead;
        productHead = p;

        return;
    }

    Product *prev = productHead;
    Product *cur = productHead->next;

    while(cur != NULL &&  strcmp(cur->pid, p->pid) < 0){
       
        prev = cur;
        cur = cur->next;
    }

    prev->next = p;
    p->next = cur;

    if(cur == NULL) productTail = p;
}

Batch *createBatch(int batchID, int qty, int unit_cost){
    Batch *b = malloc(sizeof(Batch));
    if(b == NULL) return NULL;
    
    b->next = NULL;

    b->batchID = batchID;
    b->qty = qty;
    b->unit_cost = unit_cost;

    return b;
}

void addBatch(Product *p, Batch *b){
    if(p->batchHead == NULL){
        p->batchHead = b;
        p->batchTail = b;
    }
    else{
        p->batchTail->next = b;
        p->batchTail = b;
    }
}

void importStock(FILE *fp){
    char line[128];
    int count = 0;

    while(fgets(line, sizeof(line), fp) != NULL){
        char *p1 = strstr(line, "###");
        char *p2 = strstr(line, "@@@");
        char *p3 = strstr(line, "&&&");

        char pid[16];
        char name[32];
        char qtystr[16];
        int unit_cost = atoi(p3+3);

        int len = p1 - line;
        strncpy(pid, line, len);
        pid[len] = '\0';

        len = p2 - (p1 + 3);
        strncpy(name, p1+3 , len);
        name[len] = '\0';

        len = p3 - (p2+3);
        strncpy(qtystr, p2+3, len);
        qtystr[len] = '\0';

        int qty = atoi(qtystr);

        Product *product = findProduct(pid);
        if(product == NULL){
            product = createProduct(pid, name);
            addProduct(product);
        }

        Batch *batch = createBatch(nextBatchID, qty, unit_cost);
        nextBatchID++;
        addBatch(product, batch);
        count++;
    }

    printf("OK IMPORT %d\n", count);
}

int getStock(Product *p){
    int stock = 0;

    Batch *cur = p->batchHead;

    while(cur != NULL){
        stock += cur->qty;
        cur = cur->next;
    }

    return stock;
}

void query(char *pid){
    Product *p = findProduct(pid);

    if(p == NULL){
        printf("ERR NO_PRODUCT\n");

        return;
    }

    int stock = getStock(p);

    if(p->price == -1){
        printf("QUERY %s %s price=none stock=%d\n", p->pid, p->name, stock);
    }
    else{
        printf("QUERY %s %s price=%d stock=%d\n", p->pid, p->name, p->price, stock);
    }

    if(stock == 0) return;

    Batch *cur = p->batchHead;

    while(cur != NULL){
        printf("  #%d qty=%d cost=%d\n", cur->batchID, cur->qty, cur->unit_cost);
        cur = cur->next;
    }
}

void price(char *pid, int price){
    Product *p = findProduct(pid);

    if(p == NULL){
        printf("ERR NO_PRODUCT\n");
        
        return;
    }

    p->price = price;

    printf("OK PRICE %s %d\n", pid, price);
}

int getValue(Product *p){
    int value = 0;

    Batch *cur = p->batchHead;

    while(cur != NULL){
        value += cur->qty * cur->unit_cost;
        cur = cur->next;
    }
    
    return value;
}

void report(void){
    Product *cur = productHead;

    printf("REPORT\n");

    while(cur != NULL){
        int stock = getStock(cur);

        if(stock > 0){
            printf("  %s stock=%d value=%d\n", cur->pid, stock, getValue(cur));
        }

        cur = cur->next;
    }

    printf("REVENUE %d\n", revenue);
    printf("COGS %d\n", cogs);
    printf("GIFTCOST %d\n", giftCost);
    printf("PROFIT %d\n", revenue - cogs - giftCost);
}

void setPromo(char *A, int N, char *B, int P){
    promo.exist = 1;
    strcpy(promo.A, A);
    promo.N = N;
    strcpy(promo.B, B);
    promo.P = P;

    printf("OK PROMO\n");
}

void freeAll(void){
    Product *p = productHead;
    
    while(p != NULL){
        Batch *b = p->batchHead;
        while(b != NULL){
            Batch *next = b->next;
            free(b);
            b = next;
        }   
        
        Product *next = p->next;
        free(p);
        p = next;
    }

    productHead = NULL;
    productTail = NULL;

    Cart *c = cartHead;

    while(c != NULL){
        Cart *next = c->next;
        freeCart(c);
        c = next;
    }

    cartHead = NULL;
    cartTail = NULL;
}

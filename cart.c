#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"


Cart *createCart(char *cid){
    Cart *c = malloc(sizeof(Cart));

    if(c == NULL) return NULL;

    strcpy(c->cid, cid);

    c->itemHead = NULL;
    c->itemTail = NULL;
    c->next = NULL;

    return c;
}

void addCart(Cart *c){
    if(cartHead == NULL){
        cartHead = c;
        cartTail = c;
    }
    else{
        cartTail->next = c;
        cartTail =c;
    }
}

void cart(char *cid){
    Cart *c = createCart(cid);
    
    if(c == NULL) return;

    addCart(c);

    printf("OK CART %s\n", cid);
}

Cart *findCart(char *cid){
    Cart *cur = cartHead;

    while(cur != NULL){
        if(strcmp(cur->cid, cid) == 0) return cur;

        cur = cur->next;
    }

    return NULL;
}

CartItem *createCartItem(char *pid, int qty){
    CartItem *item = malloc(sizeof(CartItem));

    if(item == NULL) return NULL;

    strcpy(item->pid, pid);

    item->qty = qty;
    item->next = NULL;

    return item;
}

void addItem(Cart *c, CartItem *item){
    if(c->itemHead == NULL){
        c->itemHead = item;
        c->itemTail = item;
    }
    else{
        c->itemTail->next = item;
        c->itemTail = item;
    }
}

CartItem *findCartItem(Cart *c, char *pid){
    CartItem *cur = c->itemHead;

    while(cur != NULL){
        if(strcmp(cur->pid, pid) == 0){
            return cur;
        }

        cur = cur->next;
    }

    return NULL;
}

void add(char *cid, char *pid, int qty){
    Cart *cart = findCart(cid);

    if(cart == NULL){
        printf("ERR NO_CART\n");

        return;
    }

    Product *product = findProduct(pid);

    if(product == NULL){
        printf("ERR NO_PRODUCT\n");

        return ;
    }

    CartItem *item = findCartItem(cart, pid);

    if(item == NULL){
        item = createCartItem(pid, qty);
        if(item == NULL) return;

        addItem(cart, item);
    }
    else{
        item->qty += qty;
    }

    printf("OK ADD %s %s %d\n", cid, pid, item->qty);
}
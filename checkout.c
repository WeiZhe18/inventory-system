#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int getCartQty(Cart *cart, char *pid){
    CartItem *item = findCartItem(cart, pid);

    if(item == NULL) return 0;

    return item->qty;
}

int hasPromotion(Cart *cart, char *pid){
    if(!promo.exist) return 0;

    if(strcmp(pid, promo.B) != 0) return 0;

    return getCartQty(cart, promo.A) >= promo.N;
}

int checkCart(Cart *cart){
    Product *p = productHead;

    while(p != NULL){
        CartItem *item = findCartItem(cart, p->pid);

        if(item != NULL){
            if(p->price < 0){
                printf("ERR NO_PRICE\n");
                
                return 0;
            }

            if(getStock(p) < item->qty){
                printf("ERR INSUFFICIENT %s\n", p->pid);

                return 0;
            }
        }

        p = p->next;
    }

    return 1;
}

int getPercent(Cart *cart, char *pid){
    if(hasPromotion(cart, pid)){
        return promo.P;
    }

    return 100;
}

int getSubtotal(Cart *cart, Product *p, int qty){
    int P = getPercent(cart, p->pid);

    return (p->price * qty *P + 50)/100;
}

int takeStock(Product *p, int qty){
    int cost = 0;

    while(qty > 0){
        Batch *b = p->batchHead;

        if(b == NULL) break;

        if(b->qty <= qty){
            cost += b->qty * b->unit_cost;
            qty -= b->qty;

            p->batchHead = b->next;

            if(p->batchHead == NULL){
                p->batchTail = NULL;
            }

            free(b);
        }
        else{
            cost += qty * b->unit_cost;
            b->qty -= qty;
            qty = 0;
        }
    }

    return cost;
}

int getTotal(Cart *cart){
    int total = 0;

    CartItem *item = cart->itemHead;

    while(item != NULL){
        Product *p = findProduct(item->pid);

        total += getSubtotal(cart, p, item->qty);
        item = item->next;
    }

    return total;
}

int getCost(Cart *cart){
    int cost = 0;

    CartItem *item = cart->itemHead;

    while(item != NULL){
        Product *p = findProduct(item->pid);

        cost += takeStock(p, item->qty);

        item = item->next;
    }

    return cost;
}

int getGiftScore(Product *p){
    return p->price - p->batchHead->unit_cost;
}

Product *findGiftProduct(void){
    Product *cur = productHead;

    Product *best = NULL;

    while(cur != NULL){

        if(cur->price != -1 && getStock(cur) > 0){
            if(best == NULL){
                best = cur;
            }
            else{
                int s1 = getGiftScore(cur);
                int s2 = getGiftScore(best);

                if(s1 < s2){
                    best = cur;
                }
                else if(s1 == s2 && strcmp(cur->pid, best->pid) < 0){
                    best = cur;
                }
            }
        }

        cur = cur->next;
    }

    return best;
}

int giveGifts(int count, Gift **giftHead, Gift **giftTail){
    int giftCost = 0;

    while(count > 0){
        Product *p = findGiftProduct();

        if(p == NULL) break;

        int unit_cost = getGiftUnitCost(p);
        Gift *g = createGift(p->pid, unit_cost);

        if(g != NULL){
            addGift(giftHead, giftTail, g);
        }

        giftCost += takeStock(p, 1);

        count--;
    }

    return giftCost;
}

Gift *createGift(char *pid, int unit_cost){
    Gift *g = malloc(sizeof(Gift));

    if(g == NULL) return NULL;

    strcpy(g->pid, pid);
    g->unit_cost = unit_cost;
    g->next = NULL;

    return g;
}

void addGift(Gift **head, Gift **tail, Gift *g){
    if(*head == NULL){
        *head = g;
        *tail = g;
    }
    else{
        (*tail)->next = g;
        *tail = g;
    }
}

int getGiftUnitCost(Product *p){
    return p->batchHead->unit_cost;
}

Cart *removeCart(char *cid){
    Cart *prev = NULL;
    Cart *cur = cartHead;

    while(cur != NULL){
        if(strcmp(cur->cid, cid) == 0){
            if(prev == NULL){
                cartHead = cur->next;
            }
            else{
                prev->next = cur->next;
            }

            if(cur == cartTail){
                cartTail = prev;
            }

            cur->next = NULL;

            return cur;
        }

        prev = cur;
        cur = cur->next;
    }

    return NULL;
}

void checkout(char *cid){
    Cart *cart = removeCart(cid);

    if(cart == NULL){
        printf("ERR NO_CART\n");

        return;
    }
    
    if(!checkCart(cart)){
        freeCart(cart);
        return;
    }

    int total = getTotal(cart);
    int cost = getCost(cart);

    Gift *giftHead = NULL;
    Gift *giftTail = NULL;

    int giftCount = total/1000;
    int gift_cost = giveGifts(giftCount, &giftHead, &giftTail);
    int profit = total - cost - gift_cost;
    int given = 0;

    Gift *tmp = giftHead;

    while(tmp != NULL){
    given++;
    tmp = tmp->next;
    }
    revenue += total;
    cogs += cost;
    giftCost += gift_cost;

    printf("RECEIPT %s\n", cid);

    printReceiptItems(cart);

    printf("TOTAL %d\n", total);
    printf("COST %d\n", cost);

    printGiftLines(giftHead, giftCount, given);

    printf("PROFIT %d\n", profit);

    freeCart(cart);
    freeGiftList(giftHead);
}

void printItemLine(Cart *cart, Product *p, int qty){
    int subtotal = getSubtotal(cart, p ,qty);
    int P = getPercent(cart, p->pid);

    if(P == 100){
        printf("  %s x%d @%d = %d\n", p->pid, qty, p->price, subtotal);
    }
    else{
        printf("  %s x%d @%d *%d%% = %d\n", p->pid, qty, p->price, P, subtotal);
    }
}

void printReceiptItems(Cart *cart){
    Product *p = productHead;

    while(p != NULL){
        int qty = getCartQty(cart, p->pid);
        
        if(qty > 0){
            printItemLine(cart, p, qty);
        }

        p = p->next;
    }
}

void printGiftLines(Gift *giftHead, int requested, int given){
    if(given == 0){
        printf("GIFT none\n");
    }
    else{
        Gift *cur = giftHead;

        while(cur != NULL){
            printf("GIFT %s @%d\n", cur->pid, cur->unit_cost);
            cur = cur->next;
        }
    }

    if(given < requested){
        printf("GIFT_SHORT %d\n", requested - given);
    }
}

void freeCart(Cart *cart){
    CartItem *item = cart->itemHead;

    while(item != NULL){
        CartItem *next = item->next;
        free(item);
        item = next;
    }

    free(cart);
}

void freeGiftList(Gift *head){
    while(head != NULL){
        Gift *next = head->next;
        free(head);
        head = next;
    }
}
#ifndef STORE_H
#define STORE_H
#include <stdio.h>

extern int nextBatchID;

void importStock(FILE *fp);
void importFile(char *filename);

typedef struct Batch{
    int batchID;
    int qty;
    int unit_cost;

    struct Batch *next;
}Batch;

typedef struct Product {
    char pid[16];
    char name[32];
    int price;

    struct Batch *batchHead;
    struct Batch *batchTail;

    struct  Product *next;
}Product;

typedef struct CartItem {
    char pid[16];
    int qty;

    struct CartItem *next;
}CartItem;

typedef struct Cart {
    char cid[16];

    struct CartItem *itemHead;
    struct CartItem *itemTail;

    struct Cart *next;
} Cart;

typedef struct Promotion {
    int exist;

    char A[16];
    int N;

    char B[16];
    int P;
} Promotion;

Product *findProduct(char *pid);

Product *createProduct(char *pid, char *name);

void addProduct(Product *p);

Batch *createBatch(
    int batchID,
    int qty,
    int unit_cost
);

void addBatch(Product *p, Batch *b);

int getStock(Product *p);

void query(char *pid);

void price(char *pid, int price);

void report(void);

int getValue(Product *p);

extern Cart *cartHead;
extern Cart *cartTail;

Cart *createCart(char *cid);

void addCart(Cart *c);

void cart(char *cid);

Cart *findCart(char *cid);

CartItem *createCartItem(char *pid, int qty);

void addItem(Cart *c, CartItem *item);

CartItem *findCartItem(Cart *c, char *pid);

void add(char *cid, char *pid, int qty);

int getCartQty(Cart *cart, char *pid);

int hasPromotion(Cart *cart, char *pid);

extern Promotion promo;

int checkCart(Cart *cart);

int getPercent(Cart *cart, char *pid);

int getSubtotal(Cart *car, Product *p, int qty);

int takeStock(Product *p, int qty);

int getTotal(Cart *cart);

int getCost(Cart *cart);

int getGiftScore(Product *p);

Product *findGiftProduct(void);

extern Product *productHead;
extern Product *productTail;

typedef struct Gift{
    char pid[16];
    int unit_cost;

    struct Gift *next;
} Gift;

int giveGifts(int count, Gift **giftHead, Gift **giftTail);


Gift *createGift(char *pid, int unit_cost);

void addGift(Gift **head, Gift **tail, Gift *g);

int getGiftUnitCost(Product *p);

Cart *removeCart(char *cid);

void checkout(char *cid);

extern int revenue;
extern int cogs;
extern int giftCost;

void printItemLine(Cart *cart, Product *p, int qty);

void printReceiptItems(Cart *cart);

void printGiftLines(Gift *giftHead, int requested, int given);

void freeCart(Cart *cart);

void freeGiftList(Gift *head);

void setPromo(char *A, int N, char *B, int P);

void saveData(char *filename);

void freeAll(void);

void loadData(char *filename);

#endif
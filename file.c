#include <stdio.h>
#include "store.h"
#include <string.h>

void importFile(char *filename){
    FILE *fp = fopen(filename, "r");

    if(fp == NULL){
        printf("ERR FILE_OPEN\n");

        return;
    }

    importStock(fp);
    fclose(fp);
}

void saveData(char *filename){
    FILE *fp = fopen(filename, "w");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");

        return;
    }

    int count = 0;
    Product *cur = productHead;
    while(cur != NULL){
        count++;
        cur = cur->next;
    }

    int B_count = 0;
    Product *p = productHead;
    while(p != NULL){
        Batch *b = p->batchHead;
        while(b != NULL){
            if(b->qty > 0){
                B_count++;
            }

            b = b->next;
        }

        p = p->next;
    }
    
    fprintf(fp, "NEXT_BATCH %d\n", nextBatchID);
    fprintf(fp, "PRODUCTS %d\n", count);

    Product *p_p = productHead;
    while(p_p != NULL){
        fprintf(fp, "%s %d\n", p_p->pid, p_p->price);
        fprintf(fp, "%s\n", p_p->name);
        
        p_p = p_p->next;
    }

    if(promo.exist == 1){
        fprintf(fp, "PROMO %d\n", promo.exist);
        fprintf(fp, "%s %d %s %d\n", promo.A, promo.N, promo.B, promo.P);
    }
    else fprintf(fp, "PROMO %d\n", promo.exist);

    fprintf(fp, "TOTALS %d %d %d\n", revenue, cogs, giftCost);
    fprintf(fp, "BATCHES %d\n", B_count);

    Product *p_cur = productHead;

    while(p_cur != NULL){
        Batch *b_cur = p_cur->batchHead;

        while(b_cur != NULL){
            if(b_cur->qty > 0){
                fprintf(fp, "%s %d %d %d\n", p_cur->pid, b_cur->batchID, b_cur->qty , b_cur->unit_cost);
            }

            b_cur = b_cur->next;
        }

        p_cur = p_cur->next;
    }

    fclose(fp);
    printf("OK SAVE\n");
}

void loadData(char *filename){
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");

        return ;
    }

    freeAll();

    char line[256];
    int n, k, s;

    fgets(line, sizeof(line), fp);
    sscanf(line, "%*s %d", &nextBatchID);

    fgets(line, sizeof(line), fp);
    sscanf(line, "%*s %d", &n);

    for(int i = 0 ; i < n ; i++){
        char pid[16], name[32];
        int price;

        fgets(line, sizeof(line), fp);
        sscanf(line, "%15s %d", pid, &price);

        fgets(line, sizeof(line), fp);
        int len = strlen(line);
        while(len > 0 && (line[len - 1] == '\n' || line[len-1] == '\r')) line[--len] = '\0';
        strcpy(name, line);

        Product *p = createProduct(pid, name);
        p->price = price;
        addProduct(p);        
    }

    fgets(line, sizeof(line), fp);
    sscanf(line, "%*s %d", &k);

    if(k == 1){
        char A[16], B[16];
        int N, P;

        fgets(line, sizeof(line), fp);
        sscanf(line, "%15s %d %15s %d", A, &N, B, &P);

        strcpy(promo.A, A);
        promo.N = N;
        strcpy(promo.B, B);
        promo.P = P;
        promo.exist = 1;
    }
    else promo.exist = 0;  
    
    fgets(line, sizeof(line), fp);
    sscanf(line, "%*s %d %d %d", &revenue, &cogs, &giftCost);

    fgets(line, sizeof(line), fp);
    sscanf(line, "%*s %d", &s);

    for(int i = 0 ; i < s ; i++){
        char pid[16];
        int batch_id, qty, unit_cost;

        fgets(line, sizeof(line), fp);
        sscanf(line, "%15s %d %d %d", pid, &batch_id, &qty, &unit_cost);
        
        Product *p = findProduct(pid);

        if(p != NULL){
            addBatch(p, createBatch(batch_id, qty, unit_cost));
        }
    }

    fclose(fp);
    printf("OK LOAD\n");
}
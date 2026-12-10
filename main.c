#include <stdio.h>
#include <stdlib.h>
#include "store.h"
#include <string.h>

int main(void){
    char line[256];

    while(fgets(line, sizeof(line), stdin) != NULL){
        char cmd[16];

        if(sscanf(line, "%15s", cmd) != 1) continue;

        if(strcmp(cmd, "IMPORT") == 0){
            char filename[128];
            if(sscanf(line, "%*s %127s", filename) == 1) importFile(filename);
        }
        else if(strcmp(cmd, "PRICE") == 0){
            char pid[16];
            int pid_value;

            if(sscanf(line, "%*s %15s %d", pid, &pid_value) == 2) price(pid, pid_value);
        }
        else if(strcmp(cmd, "QUERY") == 0){
            char pid[16];

            if(sscanf(line, "%*s %15s", pid) == 1) query(pid);
        }
        else if(strcmp(cmd, "REPORT") == 0){
            report();
        }
        else if(strcmp(cmd, "QUIT") == 0){
            freeAll();
            printf("BYE\n");

            return 0;
        }
        else if(strcmp(cmd, "CART") == 0){
            char cid[16];

            if(sscanf(line, "%*s %15s", cid) == 1) cart(cid);
        }
        else if(strcmp(cmd, "ADD") == 0){
            char pid[16], cid[16];
            int qty;

            if(sscanf(line, "%*s %15s %15s %d", cid, pid, &qty) == 3) add(cid, pid, qty);
        }
        else if(strcmp(cmd, "CHECKOUT") == 0){
            char cid[16];
            
            if(sscanf(line, "%*s %15s", cid) == 1) checkout(cid);
        }
        else if(strcmp(cmd, "PROMO") == 0){
            char A[16], B[16];
            int N, P;

            if(sscanf(line, "%*s %15s %d %15s %d", A, &N, B, &P) == 4) setPromo(A, N, B, P);
        }
        else if(strcmp(cmd, "SAVE") == 0){
            char filename[128];

            if(sscanf(line, "%*s %127s", filename) == 1) saveData(filename);
        }
        else if(strcmp(cmd, "LOAD") == 0){
            char filename[128];

            if(sscanf(line, "%*s %127s", filename) == 1) loadData(filename);
        }
        else if(strcmp(cmd, "HOTDOG") == 0){
            printf("      ________________\n");
            printf("   .-'                '-.\n");
            printf("<====(    HOT DOG     )====>\n");
            printf("   '-.________________.-'\n");
        }
    }

    return 0;
}
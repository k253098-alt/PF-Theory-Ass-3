#include <stdio.h>
#include<string.h>

typedef struct {
    int id;
    int popularity;
    int lastAccess;
    int inUse;
} Book;

int findBook(Book shelf[], int capacity, int id) {
    for(int i = 0; i < capacity; i++) {
        if(shelf[i].inUse && shelf[i].id == id)
            return i;
    }
    return -1;
}

int findLRU(Book shelf[], int capacity) {
    int lruIndex = -1;
    int minAccess = 1e9;

    for(int i = 0; i < capacity; i++) {
        if(shelf[i].inUse && shelf[i].lastAccess < minAccess) {
            minAccess = shelf[i].lastAccess;
            lruIndex = i;
        }
    }
    return lruIndex;
}

int findEmptySlot(Book shelf[], int capacity) {
    for(int i = 0; i < capacity; i++) {
        if(!shelf[i].inUse)
            return i;
    }
    return -1;
}

int main() {
    int capacity, Q;
    //printf("Enter capacity and number of operations\n");
    scanf("%d %d", &capacity, &Q);

    Book shelf[capacity];

    for(int i = 0; i < capacity; i++)
        shelf[i].inUse = 0;

    int timer = 0;

    while(Q--) {
        char op[10];
        //printf("Enter operation (add/access)\n");
        scanf("%s", op);

        if(strcmp(op, "ADD") == 0 || strcmp(op, "add") == 0) {
            int x, y;
           // printf("Enter ID and popularity of book\n");
            scanf("%d %d", &x, &y);
            timer++;

            int pos = findBook(shelf, capacity, x);

            if(pos != -1) {
                
                shelf[pos].popularity = y;
                shelf[pos].lastAccess = timer;
            } 
            else {
                
                int empty = findEmptySlot(shelf, capacity);

                if(empty != -1) {
                    pos = empty;  
                } else {
                    
                    int lru = findLRU(shelf, capacity);
                    pos = lru;
                }

                shelf[pos].id = x;
                shelf[pos].popularity = y;
                shelf[pos].lastAccess = timer;
                shelf[pos].inUse = 1;
            }
        }

        else if(strcmp(op, "ACCESS") == 0 || strcmp(op, "access") == 0) {
            int x;
            //printf("Enter ID of book\n");
            scanf("%d", &x);
            timer++;

            int pos = findBook(shelf, capacity, x);

            if(pos == -1) {
                printf("-1\n");
            } else {
                printf("%d\n", shelf[pos].popularity);
                shelf[pos].lastAccess = timer;
            }
        }
    }

    return 0;
}

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BOOKS 100
typedef struct {
    int id;
    int popularity;
    int lastAccess;
    int valid;
} Book;

int main() {
    int capacity, Q;
    int i, j;
    int x, y;
    char op[10];

    scanf("%d %d", &capacity, &Q);

    Book shelf[MAX_BOOKS];
    for(i = 0; i < capacity; i++) {
        shelf[i].valid = 0;
    }

    int currentTime = 0;

    for(i = 0; i < Q; i++) {
        scanf("%s", op);
        if(strcmp(op, "ADD") == 0) {
            scanf("%d %d", &x, &y);
            int found = 0;

            for(j = 0; j < capacity; j++) {
                if(shelf[j].valid && shelf[j].id == x) {
                    shelf[j].popularity = y;
                    shelf[j].lastAccess = currentTime++;
                    found = 1;
                    break;
                }
            }
            if(!found) {
                int added = 0;
                for(j = 0; j < capacity; j++) {
                    if(!shelf[j].valid) {
                        shelf[j].id = x;
                        shelf[j].popularity = y;
                        shelf[j].lastAccess = currentTime++;
                        shelf[j].valid = 1;
                        added = 1;
                        break;
                    }
                }

                if(!added) {
                    int lruIndex = 0;
                    int minTime = shelf[0].lastAccess;
                    for(j = 1; j < capacity; j++) {
                        if(shelf[j].lastAccess < minTime) {
                            minTime = shelf[j].lastAccess;
                            lruIndex = j;
                        }
                    }
                    shelf[lruIndex].id = x;
                    shelf[lruIndex].popularity = y;
                    shelf[lruIndex].lastAccess = currentTime++;
                    shelf[lruIndex].valid = 1;
                }
            }
        } else if(strcmp(op, "ACCESS") == 0) {
            scanf("%d", &x);
            int found = 0;
            for(j = 0; j < capacity; j++) {
                if(shelf[j].valid && shelf[j].id == x) {
                    printf("%d\n", shelf[j].popularity);
                    shelf[j].lastAccess = currentTime++;
                    found = 1;
                    break;
                }
            }
            if(!found) {
                printf("-1\n");
            }
        }
    }
    system("pause");
    return 0;
}


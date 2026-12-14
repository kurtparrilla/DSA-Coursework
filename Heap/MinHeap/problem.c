#include <stdio.h>
#include "bridge.h"

/*  TODO: Return the minimum total gold needed to join all planks into one. */
int minBridgeCost(MinHeap *H) {
    int total = 0;
    int a = 0;
    int  b = 0;
    while(1){
        a = deleteMin(H);
        b = deleteMin(H);
        if (a == -1) {
            return 0;
        }
        if (b == -1) {
            return total;
        }
        total += (a + b);
        insert(H, (a + b));
    }
    return total;
}

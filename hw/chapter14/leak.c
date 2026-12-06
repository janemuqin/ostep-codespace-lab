#include <stdlib.h>

int main(void) {
    int *p = (int *)malloc(10 * sizeof(int));
    p[0] = 42;
    return 0;
}

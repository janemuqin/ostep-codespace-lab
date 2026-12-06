#include <stdlib.h>

int main(void) {
    int *data = (int *)malloc(10 * sizeof(int));
    free(data + 5);
    return 0;
}

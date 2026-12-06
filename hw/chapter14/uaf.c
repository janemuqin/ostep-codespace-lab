#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *data = (int *)malloc(10 * sizeof(int));
    data[0] = 99;
    free(data);
    printf("%d\n", data[0]);
    return 0;
}

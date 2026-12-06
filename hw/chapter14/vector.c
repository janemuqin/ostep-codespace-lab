#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} Vector;

void vec_init(Vector *v) {
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

void vec_push(Vector *v, int val) {
    if (v->size == v->capacity) {
        size_t new_cap = (v->capacity == 0) ? 4 : v->capacity * 2;
        int *tmp = (int *)realloc(v->data, new_cap * sizeof(int));
        if (!tmp) exit(1);
        v->data = tmp;
        v->capacity = new_cap;
    }
    v->data[v->size++] = val;
}

void vec_free(Vector *v) {
    free(v->data);
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int main(void) {
    Vector v;
    vec_init(&v);
    for (int i = 0; i < 10; i++) vec_push(&v, i * 10);
    printf("size=%zu cap=%zu last=%d\n", v.size, v.capacity, v.data[v.size - 1]);
    vec_free(&v);
    return 0;
}

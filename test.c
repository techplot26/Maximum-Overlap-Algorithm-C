
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct { char **v; size_t n, cap; } List;

static void fail(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}

static void *allocate(size_t bytes) {
    void *p = malloc(bytes);
    if (!p) fail("Out of memory");
    return p;
}

static void append(List *a, char *s) {
    if (a->n == a->cap) {
        if (a->cap > SIZE_MAX / (2 * sizeof(char *))) fail("Too many fragments");
        size_t next = a->cap ? 2 * a->cap : 8;
        char **p = realloc(a->v, next * sizeof(char *));
        if (!p) fail("Out of memory");
        a->v = p;
        a->cap = next;
    }
    a->v[a->n++] = s;
}

static char *duplicate(const char *s) {
    size_t len = strlen(s);
    char *copy = allocate(len + 1);
    memcpy(copy, s, len + 1);
    return copy;
}

static char *read_line(FILE *f) {
    size_t cap = 128, len = 0;
    char *s = allocate(cap);
    int ch;
    while ((ch = fgetc(f)) != EOF && ch != '\n') {
        if (len + 1 == cap) {
            if (cap > SIZE_MAX / 2) fail("Line too long");
            cap *= 2;
            char *p = realloc(s, cap);
            if (!p) fail("Out of memory");
            s = p;
        }
        s[len++] = (char)ch;
    }
    if (ferror(f)) fail("Input read failed");
    if (ch == EOF && len == 0) { free(s); return NULL; }
    if (len && s[len - 1] == '\r') --len;
    s[len] = '\0';
    return s;
}

static void erase(List *a, size_t i) {
    free(a->v[i]);
    for (size_t j = i + 1; j < a->n; ++j) a->v[j - 1] = a->v[j];
    --a->n;
}

static void prune(List *a) {
    for (size_t i = 0; i < a->n;) {
        int redundant = 0;
        for (size_t j = 0; j < a->n; ++j)
            if (i != j && strstr(a->v[j], a->v[i]) &&
                (strlen(a->v[j]) > strlen(a->v[i]) || j < i)) {
                redundant = 1;
                break;
            }
        if (redundant) erase(a, i);
        else ++i;
    }
}

static size_t overlap(const char *a, const char *b) {
    size_t na = strlen(a), nb = strlen(b), k = na < nb ? na : nb;
    while (k && memcmp(a + na - k, b, k) != 0) --k;
    return k;
}

static char *merge(const char *a, const char *b, size_t k) {
    size_t na = strlen(a), extra = strlen(b) - k;
    if (na > SIZE_MAX - extra - 1) fail("Result too long");
    char *result = allocate(na + extra + 1);
    memcpy(result, a, na);
    memcpy(result + na, b + k, extra);
    result[na + extra] = '\0';
    return result;
}

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "Usage: %s input.txt\n", argv[0]); return 1; }
    FILE *f = fopen(argv[1], "r");
    if (!f) { perror(argv[1]); return 1; }
    List parts = {0}, original = {0};
    char *s;
    while ((s = read_line(f)) != NULL) {
        if (!*s) { free(s); continue; }
        append(&original, duplicate(s));
        append(&parts, s);
    }
    fclose(f);
    prune(&parts);

    while (parts.n > 1) {
        size_t best = 0, bi = 0, bj = 1;
        for (size_t i = 0; i < parts.n; ++i)
            for (size_t j = 0; j < parts.n; ++j)
                if (i != j) {
                    size_t k = overlap(parts.v[i], parts.v[j]);
                    if (k > best) { best = k; bi = i; bj = j; }
                }
        char *joined = merge(parts.v[bi], parts.v[bj], best);
        if (bi > bj) { erase(&parts, bi); erase(&parts, bj); }
        else { erase(&parts, bj); erase(&parts, bi); }
        append(&parts, joined);
        prune(&parts);
    }

    const char *result = parts.n ? parts.v[0] : "";
    int valid = 1;
    for (size_t i = 0; i < original.n; ++i)
        if (!strstr(result, original.v[i])) valid = 0;
    printf("Reconstruction: %s\nLength: %zu\nVerified: %s\n",
           result, strlen(result), valid ? "yes" : "NO");
    for (size_t i = 0; i < original.n; ++i) free(original.v[i]);
    free(original.v);
    for (size_t i = 0; i < parts.n; ++i) free(parts.v[i]);
    free(parts.v);
    return valid ? EXIT_SUCCESS : EXIT_FAILURE;
}

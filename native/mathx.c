#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif

typedef struct {
    double x;
    double y;
} Point;

EXPORT int add(int a, int b) {
    return a + b;
}

EXPORT double distance(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return __builtin_sqrt(dx * dx + dy * dy);
}

EXPORT char* greet(const char* name) {
    const char* prefix = "Hello, ";
    size_t len = strlen(prefix) + strlen(name) + 1;
    char* out = (char*)malloc(len);
    if (out == NULL) return NULL;
    strcpy(out, prefix);
    strcat(out, name);
    return out;
}

EXPORT void free_string(char* p) {
    free(p);
}

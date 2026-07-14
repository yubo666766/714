#include "global.h"

void initContext(Context *ctx) {
    ctx->parray = NULL;
    ctx->parrayRows = 0;
    ctx->index = 0;
    for (int i = 0; i < MAXNUM; i++) {
        ctx->visited[i] = 0;
        ctx->path[i][0] = '\0';
    }
    for (int i = 0; i < 2 * MAXNUM; i++) {
        ctx->guidePath[i] = NULL;
    }
}

void freeContext(Context *ctx) {
    if (ctx->parray != NULL) {
        for (int i = 0; i < ctx->parrayRows; i++) {
            if (ctx->parray[i] != NULL) {
                free(ctx->parray[i]);
            }
        }
        free(ctx->parray);
        ctx->parray = NULL;
        ctx->parrayRows = 0;
    }
}

int locate(ALGraph graph, char *e) {
    int i = 0;
    for (i = 0; i < graph.nodenum; i++) {
        if (strcmp(e, graph.roadlist[i].data) == 0) {
            return i;
        }
    }
    return -1;
}

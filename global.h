#ifndef GLOBAL_H
#define GLOBAL_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXNUM 100
#define INF 32767

typedef struct stCNode {
    int index;
    struct stCNode *next;
    int length;
} CNode;

typedef struct stHNode {
    char data[10];
    CNode *first;
} HNode, RoadList[MAXNUM];

typedef struct stGraph {
    RoadList roadlist;
    int nodenum;
    int edgnum;
} ALGraph;

typedef struct stContext {
    double **parray;
    int visited[MAXNUM];
    char path[MAXNUM][10];
    char *guidePath[2 * MAXNUM];
    int index;
    int parrayRows;
} Context;

void initContext(Context *ctx);
void freeContext(Context *ctx);
int locate(ALGraph graph, char *e);

#endif

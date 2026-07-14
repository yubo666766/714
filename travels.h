#ifndef TRAVELS_H
#define TRAVELS_H

#include "global.h"

void DFSTraverse(ALGraph graph, Context *ctx);
void DFS(ALGraph graph, int i, Context *ctx);
int isedg(ALGraph graph, char *e1, char *e2);
void shortPath(ALGraph graph, int path[][MAXNUM], double shortpath[][MAXNUM], Context *ctx);
void printPath(ALGraph graph, int path[][MAXNUM], double shortpath[][MAXNUM], int i, int j);
int islooptest(ALGraph graph);
void minDistance(ALGraph graph, int path[][MAXNUM], double shortpath[][MAXNUM], Context *ctx);
int getlength(ALGraph graph, int i, int j);

#endif

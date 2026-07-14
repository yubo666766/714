#ifndef GRAPH_H
#define GRAPH_H

#include "global.h"

void createGraph(ALGraph *graph);
void printGraph(ALGraph *graph, Context *ctx);
void createGuideGraph(ALGraph *graph, ALGraph *guidgraph, Context *ctx);
void saveGraph(ALGraph *graph);
void loadGraph(ALGraph *graph);
void transToMatrix(ALGraph *graph, Context *ctx);
int getEdgeNum(ALGraph *graph, char vertexName[10]);
void createGuideGraphEX(ALGraph *graph, ALGraph *guidgraph, int n, Context *ctx);

#endif

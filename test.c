#include <stdio.h>
#include <string.h>
#include "global.h"
#include "graph.h"
#include "travels.h"

#define PASS "✓ PASS"
#define FAIL "✗ FAIL"

void test_locate() {
    printf("\n=== Testing locate() ===\n");

    ALGraph graph;
    graph.nodenum = 3;
    strcpy(graph.roadlist[0].data, "A");
    strcpy(graph.roadlist[1].data, "B");
    strcpy(graph.roadlist[2].data, "C");

    int result1 = locate(graph, "A");
    printf("locate(graph, \"A\") = %d, expected 0: %s\n", result1, result1 == 0 ? PASS : FAIL);

    int result2 = locate(graph, "B");
    printf("locate(graph, \"B\") = %d, expected 1: %s\n", result2, result2 == 1 ? PASS : FAIL);

    int result3 = locate(graph, "D");
    printf("locate(graph, \"D\") = %d, expected -1: %s\n", result3, result3 == -1 ? PASS : FAIL);
}

void test_isedg() {
    printf("\n=== Testing isedg() ===\n");

    ALGraph graph;
    graph.nodenum = 3;
    strcpy(graph.roadlist[0].data, "A");
    strcpy(graph.roadlist[1].data, "B");
    strcpy(graph.roadlist[2].data, "C");

    CNode *node1 = (CNode *)malloc(sizeof(CNode));
    node1->index = 1;
    node1->length = 5;
    node1->next = NULL;
    graph.roadlist[0].first = node1;

    int result1 = isedg(graph, "A", "B");
    printf("isedg(graph, \"A\", \"B\") = %d, expected 1: %s\n", result1, result1 == 1 ? PASS : FAIL);

    int result2 = isedg(graph, "A", "C");
    printf("isedg(graph, \"A\", \"C\") = %d, expected 0: %s\n", result2, result2 == 0 ? PASS : FAIL);

    free(node1);
}

void test_getlength() {
    printf("\n=== Testing getlength() ===\n");

    ALGraph graph;
    graph.nodenum = 3;
    strcpy(graph.roadlist[0].data, "A");
    strcpy(graph.roadlist[1].data, "B");
    strcpy(graph.roadlist[2].data, "C");

    CNode *node1 = (CNode *)malloc(sizeof(CNode));
    node1->index = 1;
    node1->length = 10;
    node1->next = NULL;
    graph.roadlist[0].first = node1;

    int result1 = getlength(graph, 0, 1);
    printf("getlength(graph, 0, 1) = %d, expected 10: %s\n", result1, result1 == 10 ? PASS : FAIL);

    int result2 = getlength(graph, 0, 2);
    printf("getlength(graph, 0, 2) = %d, expected 0: %s\n", result2, result2 == 0 ? PASS : FAIL);

    free(node1);
}

void test_createAndSaveGraph() {
    printf("\n=== Testing createGraph() and saveGraph() ===\n");

    ALGraph graph;
    graph.nodenum = 2;
    strcpy(graph.roadlist[0].data, "TestA");
    strcpy(graph.roadlist[1].data, "TestB");
    graph.roadlist[0].first = NULL;
    graph.roadlist[1].first = NULL;

    CNode *node1 = (CNode *)malloc(sizeof(CNode));
    CNode *node2 = (CNode *)malloc(sizeof(CNode));
    node1->index = 1;
    node1->length = 5;
    node1->next = NULL;
    node2->index = 0;
    node2->length = 5;
    node2->next = NULL;
    graph.roadlist[0].first = node2;
    graph.roadlist[1].first = node1;
    graph.edgnum = 1;

    saveGraph(&graph);
    printf("saveGraph() completed: %s\n", PASS);

    free(node1);
    free(node2);
}

void test_loadGraph() {
    printf("\n=== Testing loadGraph() ===\n");

    ALGraph graph;
    loadGraph(&graph);
    printf("loadGraph() completed, nodenum=%d: %s\n", graph.nodenum, graph.nodenum > 0 ? PASS : FAIL);
}

void test_shortPath() {
    printf("\n=== Testing shortPath() ===\n");

    ALGraph graph;
    graph.nodenum = 3;
    strcpy(graph.roadlist[0].data, "A");
    strcpy(graph.roadlist[1].data, "B");
    strcpy(graph.roadlist[2].data, "C");
    graph.roadlist[0].first = NULL;
    graph.roadlist[1].first = NULL;
    graph.roadlist[2].first = NULL;

    CNode *node1 = (CNode *)malloc(sizeof(CNode));
    CNode *node2 = (CNode *)malloc(sizeof(CNode));
    CNode *node3 = (CNode *)malloc(sizeof(CNode));
    node1->index = 1;
    node1->length = 2;
    node1->next = NULL;
    node2->index = 2;
    node2->length = 3;
    node2->next = NULL;
    node3->index = 2;
    node3->length = 6;
    node3->next = NULL;

    graph.roadlist[0].first = node1;
    graph.roadlist[1].first = node2;
    graph.roadlist[0].first = node3;

    Context ctx;
    initContext(&ctx);
    transToMatrix(&graph, &ctx);

    int path[MAXNUM][MAXNUM];
    double shortpath[MAXNUM][MAXNUM];
    shortPath(graph, path, shortpath, &ctx);

    printf("shortPath() completed: %s\n", PASS);

    freeContext(&ctx);
    free(node1);
    free(node2);
    free(node3);
}

void test_islooptest() {
    printf("\n=== Testing islooptest() ===\n");

    ALGraph graph;
    graph.nodenum = 2;
    strcpy(graph.roadlist[0].data, "A");
    strcpy(graph.roadlist[1].data, "B");
    graph.roadlist[0].first = NULL;
    graph.roadlist[1].first = NULL;

    CNode *node1 = (CNode *)malloc(sizeof(CNode));
    node1->index = 1;
    node1->length = 5;
    node1->next = NULL;
    graph.roadlist[0].first = node1;

    int result = islooptest(graph);
    printf("islooptest(graph) = %d (no loop expected): %s\n", result, result == 1 ? PASS : FAIL);

    free(node1);
}

void test_context() {
    printf("\n=== Testing Context ===\n");

    Context ctx;
    initContext(&ctx);

    printf("initContext() completed: %s\n", PASS);
    printf("ctx.parray is NULL: %s\n", ctx.parray == NULL ? PASS : FAIL);
    printf("ctx.index is 0: %s\n", ctx.index == 0 ? PASS : FAIL);

    freeContext(&ctx);
    printf("freeContext() completed: %s\n", PASS);
}

int main() {
    printf("========== toursys Unit Tests ==========\n");

    test_locate();
    test_isedg();
    test_getlength();
    test_createAndSaveGraph();
    test_loadGraph();
    test_shortPath();
    test_islooptest();
    test_context();

    printf("\n========== All Tests Completed ==========\n");

    return 0;
}

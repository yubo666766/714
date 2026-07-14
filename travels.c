#include "travels.h"

void DFSTraverse(ALGraph graph, Context *ctx)
{
    int i = 0;
    ctx->index = 0;
    for (i = 0; i < graph.nodenum; i++)
    {
        ctx->visited[i] = 0;
    }
    for (i = 0; i < graph.nodenum; i++)
    {
        if (!ctx->visited[i])
        {
            DFS(graph, i, ctx);
        }
    }
}

void DFS(ALGraph graph, int i, Context *ctx)
{
    ctx->visited[i] = 1;
    strcpy(ctx->path[ctx->index++], graph.roadlist[i].data);

    CNode *p = graph.roadlist[i].first;
    while (p != NULL)
    {
        if (!ctx->visited[p->index])
        {
            DFS(graph, p->index, ctx);
            p = graph.roadlist[i].first;
        }
        else
        {
            p = p->next;
        }
    }
}

int isedg(ALGraph graph, char *e1, char *e2)
{
    int i = locate(graph, e1);
    int j = locate(graph, e2);
    CNode *p;
    for (p = graph.roadlist[i].first; p != NULL; p = p->next)
    {
        if (p->index == j)
        {
            return 1;
        }
    }
    return 0;
}

int getlength(ALGraph graph, int i, int j)
{
    CNode *p;
    for (p = graph.roadlist[i].first; p != NULL; p = p->next)
    {
        if (p->index == j)
        {
            return p->length;
        }
    }
    return 0;
}

void shortPath(ALGraph graph, int path[][MAXNUM], double shortpath[][MAXNUM], Context *ctx)
{
    int i = 0;
    int j = 0;
    int k = 0;

    for (i = 0; i < graph.nodenum; i++)
    {
        for (j = 0; j < graph.nodenum; j++)
        {
            shortpath[i][j] = ctx->parray[i][j];
            if (ctx->parray[i][j] < INF)
            {
                path[i][j] = i;
            }
        }
    }

    for (i = 0; i < graph.nodenum; i++)
    {
        for (j = 0; j < graph.nodenum; j++)
        {
            for (k = 0; k < graph.nodenum; k++)
            {
                if ((shortpath[i][k] + shortpath[k][j]) < shortpath[i][j])
                {
                    shortpath[i][j] = shortpath[i][k] + shortpath[k][j];
                    path[i][j] = k;
                }
            }
        }
    }
}

void printPath(ALGraph graph, int path[][MAXNUM], double shortpath[][MAXNUM], int i, int j)
{
    int x = path[i][j];
    if (x == i)
    {
        printf("->%s", graph.roadlist[j].data);
    }
    else
    {
        printPath(graph, path, shortpath, i, x);
        printPath(graph, path, shortpath, x, j);
    }
}

int islooptest(ALGraph graph)
{
    typedef char str[10];
    str *pnode = (str *)malloc(sizeof(str) * graph.nodenum);
    int *indegree = (int *)malloc(sizeof(int) * graph.nodenum);
    int *degarr = (int *)malloc(sizeof(int) * graph.nodenum);
    CNode *p;
    int i = 0;
    int top = 0;
    int j = 0;
    int count = 0;

    for (i = 0; i < graph.nodenum; i++)
    {
        indegree[i] = 0;
    }

    for (i = 0; i < graph.nodenum; i++)
    {
        for (p = graph.roadlist[i].first; p != NULL; p = p->next)
        {
            indegree[p->index]++;
        }
    }

    for (i = 0; i < graph.nodenum; i++)
    {
        if (indegree[i] == 0)
        {
            degarr[top++] = i;
        }
    }

    while (top != 0)
    {
        j = degarr[--top];
        strcpy(pnode[count++], graph.roadlist[j].data);

        for (p = graph.roadlist[j].first; p != NULL; p = p->next)
        {
            indegree[p->index]--;
            if (indegree[p->index] == 0)
                degarr[top++] = p->index;
        }
    }

    if (count < graph.nodenum)
    {
        printf("图中存在环路，环路是：\n");
        for (i = 0; i < graph.nodenum; i++)
        {
            for (j = 0; j < count; j++)
            {
                if (strcmp(graph.roadlist[i].data, pnode[j]) == 0)
                    break;
            }
            if (j >= count)
                printf("%s-", graph.roadlist[i].data);
        }
        free(pnode);
        free(indegree);
        free(degarr);
        return 0;
    }
    else
    {
        printf("图中不存在环路\n");
        free(pnode);
        free(indegree);
        free(degarr);
        return 1;
    }
}

void minDistance(ALGraph graph, int path[][MAXNUM], double shortpath[][MAXNUM], Context *ctx)
{
    char start[10];
    char end[10];
    int i = 0;
    int j = 0;
    char buf[100];

    shortPath(graph, path, shortpath, ctx);
    printf("请输入要查询的起点和终点名称：\n");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    while (sscanf(buf, "%s %s", start, end) != 2)
    {
        printf("输入格式错误，请重新输入起点和终点：\n");
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';
    }

    i = locate(graph, start);
    j = locate(graph, end);

    if (i == -1 || j == -1)
    {
        printf("输入的顶点不存在！\n");
        return;
    }

    printf("<%s>到<%s>的最短距离是：%f。\n", start, end, shortpath[i][j]);
    printf("<%s>到<%s>的路径是：\n", start, end);
    printf("%s", graph.roadlist[i].data);
    printPath(graph, path, shortpath, i, j);
    printf("\n");
}

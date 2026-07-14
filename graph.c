#include "graph.h"
#include "travels.h"

void createGraph(ALGraph *graph)
{
    int i = 0;
    int k = 0;
    char buf[100];
    printf("请输入图的顶点数和边数：");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    while (sscanf(buf, "%d %d", &graph->nodenum, &graph->edgnum) != 2)
    {
        printf("输入格式错误，请重新输入顶点数和边数：");
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';
    }

    for (i = 0; i < graph->nodenum; i++)
    {
        printf("请输入第%d个顶点名称：", i);
        fgets(graph->roadlist[i].data, sizeof(graph->roadlist[i].data), stdin);
        graph->roadlist[i].data[strcspn(graph->roadlist[i].data, "\n")] = '\0';
        graph->roadlist[i].first = NULL;
    }

    for (k = 0; k < graph->edgnum; k++)
    {
        printf("请输入第%d条边的起点、终点和权重：", k);
        int length = 0;
        char c1[10], c2[10];
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';
        while (sscanf(buf, "%s %s %d", c1, c2, &length) != 3)
        {
            printf("输入格式错误，请重新输入起点、终点和权重：");
            fgets(buf, sizeof(buf), stdin);
            buf[strcspn(buf, "\n")] = '\0';
        }

        int i = locate(*graph, c1);
        int j = locate(*graph, c2);

        CNode *node1 = (CNode *)malloc(sizeof(CNode));
        CNode *node2 = (CNode *)malloc(sizeof(CNode));
        node1->length = length;
        node2->length = length;
        node1->index = i;
        node2->index = j;

        node1->next = graph->roadlist[j].first;
        graph->roadlist[j].first = node1;
        node2->next = graph->roadlist[i].first;
        graph->roadlist[i].first = node2;
    }
}

void printGraph(ALGraph *graph, Context *ctx)
{
    int i = 0, j = 0;

    for (i = 0; i < graph->nodenum; i++)
    {
        printf("\t%s", graph->roadlist[i].data);
    }
    printf("\n");

    for (i = 0; i < graph->nodenum; i++)
    {
        printf("%s\t", graph->roadlist[i].data);
        for (j = 0; j < graph->nodenum; j++)
        {
            printf("%4.f\t", ctx->parray[i][j]);
        }
        printf("\n");
    }
}

void transToMatrix(ALGraph *graph, Context *ctx)
{
    int i = 0, j = 0;

    if (ctx->parray != NULL)
    {
        for (i = 0; i < ctx->parrayRows; i++)
        {
            free(ctx->parray[i]);
        }
        free(ctx->parray);
        ctx->parray = NULL;
        ctx->parrayRows = 0;
    }

    ctx->parray = (double **)malloc(sizeof(double *) * graph->nodenum);
    ctx->parrayRows = graph->nodenum;
    for (i = 0; i < graph->nodenum; i++)
    {
        ctx->parray[i] = (double *)malloc(sizeof(double) * graph->nodenum);
    }

    for (i = 0; i < graph->nodenum; i++)
    {
        for (j = 0; j < graph->nodenum; j++)
        {
            if (i == j)
            {
                ctx->parray[i][j] = 0;
            }
            else
            {
                ctx->parray[i][j] = INF;
            }
        }
    }

    for (i = 0; i < graph->nodenum; i++)
    {
        CNode *p = graph->roadlist[i].first;
        while (p != NULL)
        {
            j = p->index;
            ctx->parray[i][j] = p->length;
            p = p->next;
        }
    }
}

int getEdgeNum(ALGraph *graph, char vertexName[10])
{
    int num = 0;
    CNode *p = NULL;
    int i = locate(*graph, vertexName);
    for (p = graph->roadlist[i].first; p != NULL; p = p->next)
    {
        num++;
    }
    return num;
}

void createGuideGraph(ALGraph *graph, ALGraph *guidgraph, Context *ctx)
{
    DFSTraverse(*graph, ctx);
    int n = 0;
    int flag = 0;
    int i = 0;
    char targetVertex[10] = "";
    int isEnd = 0;

    for (i = 0; i < graph->nodenum && n < 2 * MAXNUM - 1; i++)
    {
        if (i == 0)
        {
            ctx->guidePath[n++] = ctx->path[i];
        }
        else if (i == graph->nodenum - 1)
        {
            ctx->guidePath[n++] = ctx->path[i];
            if (!isedg(*graph, ctx->path[i], ctx->path[0]))
            {
                flag = 1;
                isEnd = 1;
                strcpy(targetVertex, ctx->path[0]);
            }
        }
        else
        {
            ctx->guidePath[n++] = ctx->path[i];
            if (!isedg(*graph, ctx->path[i], ctx->path[i + 1]))
            {
                flag = 1;
                strcpy(targetVertex, ctx->path[i + 1]);
            }
        }

        if (flag)
        {
            int tempIndex = n - 1;
            while (!isedg(*graph, ctx->guidePath[tempIndex], targetVertex) && n < 2 * MAXNUM - 1)
            {
                int temp = 0;
                int mm = tempIndex;
                for (; mm >= 0; mm--)
                {
                    if (strcmp(targetVertex, ctx->guidePath[mm]) == 0)
                    {
                        temp = mm;
                        break;
                    }
                }

                if (getEdgeNum(graph, ctx->guidePath[tempIndex]) > 1)
                {
                    CNode *p = NULL;
                    int x = locate(*graph, ctx->guidePath[tempIndex]);
                    for (p = graph->roadlist[x].first; p != NULL; p = p->next)
                    {
                        if (strcmp(graph->roadlist[p->index].data, ctx->guidePath[tempIndex - 1]) != 0)
                        {
                            for (; temp < tempIndex - 1; temp++)
                            {
                                if (strcmp(graph->roadlist[p->index].data, ctx->guidePath[temp]) == 0)
                                {
                                    break;
                                }
                            }
                            if (temp != tempIndex - 1)
                            {
                                break;
                            }
                        }
                    }
                    if (p != NULL)
                    {
                        tempIndex = temp;
                    }
                    else
                    {
                        tempIndex--;
                    }
                }
                else
                {
                    tempIndex--;
                }

                if (tempIndex >= 0 && n < 2 * MAXNUM - 1)
                {
                    ctx->guidePath[n++] = ctx->guidePath[tempIndex];
                }
                else
                {
                    break;
                }
            }
            if (isEnd && n < 2 * MAXNUM)
            {
                ctx->guidePath[n] = ctx->guidePath[0];
            }
        }
        flag = 0;
    }

    printf("生成的导游图路径：\n");
    for (i = 0; i <= n; i++)
    {
        printf("->%s", ctx->guidePath[i]);
    }
    printf("\n");

    createGuideGraphEX(graph, guidgraph, n, ctx);
}

void createGuideGraphEX(ALGraph *graph, ALGraph *guidgraph, int n, Context *ctx)
{
    int i = 0, j = 0, k = 0;
    int edgnum = 0;
    CNode *node = NULL;
    CNode *p = NULL;

    for (i = 0; i < graph->nodenum; i++)
    {
        strcpy(guidgraph->roadlist[i].data, graph->roadlist[i].data);
        guidgraph->roadlist[i].first = NULL;
    }

    for (k = 0; k < n - 1; k++)
    {
        i = locate(*graph, ctx->guidePath[k]);
        j = locate(*graph, ctx->guidePath[k + 1]);
        node = (CNode *)malloc(sizeof(CNode));

        for (p = graph->roadlist[i].first; p != NULL; p = p->next)
        {
            if (p->index == j)
            {
                node->length = p->length;
                break;
            }
        }

        node->index = j;
        node->next = guidgraph->roadlist[i].first;
        guidgraph->roadlist[i].first = node;
        edgnum++;
    }

    guidgraph->nodenum = graph->nodenum;
    guidgraph->edgnum = edgnum;
}

void saveGraph(ALGraph *graph)
{
    FILE *fp;

    fp = fopen("graphParams.txt", "w");
    if (fp == NULL)
    {
        printf("保存图参数文件 %s 失败！\n", "graphParams.txt");
        return;
    }
    fprintf(fp, "%d %d\n", graph->nodenum, graph->edgnum);
    fclose(fp);

    fp = fopen("graphVertex.txt", "w");
    if (fp == NULL)
    {
        printf("保存图顶点文件 %s 失败！\n", "graphVertex.txt");
        return;
    }
    int i = 0;
    for (i = 0; i < graph->nodenum; i++)
    {
        fprintf(fp, "%s\n", graph->roadlist[i].data);
    }
    fclose(fp);

    fp = fopen("graphEdge.txt", "w");
    if (fp == NULL)
    {
        printf("保存图边文件 %s 失败！\n", "graphEdge.txt");
        return;
    }
    i = 0;
    CNode *p = NULL;
    for (i = 0; i < graph->nodenum; i++)
    {
        for (p = graph->roadlist[i].first; p != NULL; p = p->next)
        {
            fprintf(fp, "%s %s %d\n", graph->roadlist[i].data, graph->roadlist[p->index].data, p->length);
        }
    }
    fclose(fp);
    printf("图保存成功！\n");
}

void loadGraph(ALGraph *graph)
{
    FILE *fp;

    fp = fopen("graphParams.txt", "r");
    if (fp == NULL)
    {
        printf("加载图参数文件 %s 失败！\n", "graphParams.txt");
        graph->nodenum = 0;
        graph->edgnum = 0;
        return;
    }
    if (fscanf(fp, "%d %d", &graph->nodenum, &graph->edgnum) != 2)
    {
        printf("图参数文件格式错误！\n");
        graph->nodenum = 0;
        graph->edgnum = 0;
        fclose(fp);
        return;
    }
    fclose(fp);
    
    if (graph->nodenum <= 0 || graph->nodenum > MAXNUM)
    {
        printf("顶点数无效！\n");
        graph->nodenum = 0;
        graph->edgnum = 0;
        return;
    }

    fp = fopen("graphVertex.txt", "r");
    if (fp == NULL)
    {
        printf("加载图顶点文件 %s 失败！\n", "graphVertex.txt");
        return;
    }
    int i = 0;
    for (i = 0; i < graph->nodenum; i++)
    {
        fscanf(fp, "%s\n", graph->roadlist[i].data);
        graph->roadlist[i].first = NULL;
    }
    fclose(fp);

    fp = fopen("graphEdge.txt", "r");
    if (fp == NULL)
    {
        printf("加载图边文件 %s 失败！\n", "graphEdge.txt");
        return;
    }
    int length = 0;
    CNode *p = NULL;
    char v1[10] = "";
    char v2[10] = "";
    while (fscanf(fp, "%s %s %d", v1, v2, &length) != EOF)
    {
        i = locate(*graph, v1);
        p = (CNode *)malloc(sizeof(CNode));
        p->length = length;
        p->index = locate(*graph, v2);
        p->next = graph->roadlist[i].first;
        graph->roadlist[i].first = p;
    }
    fclose(fp);
    printf("图加载成功！\n");
}

#include "main.h"
#include <ctype.h>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    printf("程序启动...\n");
    
    ALGraph graph;
    printf("ALGraph 声明完成\n");
    
    ALGraph guidegraph;
    printf("guidegraph 声明完成\n");
    
    Context ctx;
    printf("Context 声明完成\n");
    
    int opt = 0;
    char buf[100];
    printf("基本变量声明完成\n");
    
    int (*path)[MAXNUM] = (int (*)[MAXNUM])malloc(sizeof(int) * MAXNUM * MAXNUM);
    printf("path 内存分配完成\n");
    
    double (*shortpath)[MAXNUM] = (double (*)[MAXNUM])malloc(sizeof(double) * MAXNUM * MAXNUM);
    printf("shortpath 内存分配完成\n");
    
    if (path == NULL || shortpath == NULL)
    {
        printf("内存分配失败！\n");
        return 0;
    }

    printf("初始化上下文...\n");
    initContext(&ctx);
    printf("上下文初始化完成\n");

    printf("加载图数据...\n");
    loadGraph(&graph);
    printf("图加载完成，顶点数: %d，边数: %d\n", graph.nodenum, graph.edgnum);
    
    if (graph.nodenum <= 0)
    {
        printf("图加载失败或顶点数无效，程序退出！\n");
        free(path);
        free(shortpath);
        freeContext(&ctx);
        return 0;
    }
    
    printf("转换为邻接矩阵...\n");
    transToMatrix(&graph, &ctx);
    printf("邻接矩阵转换完成\n");

    printf("调用 usermenu...\n");
    if (usermenu() == 0)
    {
        printf("usermenu 返回 0，退出...\n");
        free(path);
        free(shortpath);
        freeContext(&ctx);
        return 0;
    }

    showMenu();
    while (1)
    {
        printf("请输入您的选择：");
        if (fgets(buf, sizeof(buf), stdin) == NULL)
        {
            continue;
        }
        buf[strcspn(buf, "\n")] = '\0';

        while (1)
        {
            if (buf[0] == '\0')
            {
                printf("请输入有效的数字（0-5），请重新输入：");
                if (fgets(buf, sizeof(buf), stdin) == NULL)
                {
                    continue;
                }
                buf[strcspn(buf, "\n")] = '\0';
            }
            else if (!isdigit(buf[0]))
            {
                printf("您输入的不是数字，请重新输入选择：");
                if (fgets(buf, sizeof(buf), stdin) == NULL)
                {
                    continue;
                }
                buf[strcspn(buf, "\n")] = '\0';
            }
            else if (atoi(buf) < 0 || atoi(buf) > 5)
            {
                printf("请输入有效的数字（0-5），请重新输入：");
                if (fgets(buf, sizeof(buf), stdin) == NULL)
                {
                    continue;
                }
                buf[strcspn(buf, "\n")] = '\0';
            }
            else
            {
                opt = atoi(buf);
                break;
            }
        }

        switch (opt)
        {
            case 0:
                free(path);
                free(shortpath);
                freeContext(&ctx);
                return 0;
            case 1:
                createGraph(&graph);
                saveGraph(&graph);
                transToMatrix(&graph, &ctx);
                printf("\n");
                break;
            case 2:
                printGraph(&graph, &ctx);
                printf("\n");
                break;
            case 3:
                createGuideGraph(&graph, &guidegraph, &ctx);
                printf("\n");
                break;
            case 4:
                transToMatrix(&guidegraph, &ctx);
                printGraph(&guidegraph, &ctx);
                islooptest(guidegraph);
                transToMatrix(&graph, &ctx);
                printf("\n");
                break;
            case 5:
                minDistance(graph, path, shortpath, &ctx);
                printf("\n");
                break;
        }
    }

    freeContext(&ctx);
    return 0;
}

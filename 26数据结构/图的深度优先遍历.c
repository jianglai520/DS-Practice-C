//
// Created by Jianglai on 2026/12/3.
// 图的深度优先遍历
/*
DFS 的本质就是一条路走到黑，能往深处走就往深处走，走不动了就退回一步，再找别的路

程序整体思路：
读入图的顶点数，边数和访问起点编号；
用邻接矩阵 g 存储无向图；
从 s 出现做 DFS，按照编号从小到大访问邻居；
输出访问顺序，并判断图是否连通。
 */

#include <stdio.h>
#define MAXN 1005  // 宏定义数组最大容量

int g[MAXN][MAXN];  // 邻接矩阵
int visited[MAXN];  // 顶点是否被访问标志
int n, m, s;  // 无向图的顶点数、边数、指定起点编号
int cnt = 0;  // 记录已经访问的顶点数，最后判断图的连通性

void dfs(int u)
{
    visited[u] = 1;  // 标记u已经访问
    printf("%d ", u);  // 输出当前结点u
    cnt++;  // 访问顶点数 + 1

    // 从编号1到n依次找邻居，天然保证小的编号优先
    for (int v = 1; v <= n; v++)
    {
        if (visited[v] == 0 && g[u][v] == 1)  // 找到没访问过的邻居
        {
            dfs(v);  //递归深入
        }
    }
}

int main()
{
    scanf("%d %d %d", &n, &m, &s);

    // 初始化邻接矩阵
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            g[i][j] = 0;
        }
    }

    for (int i = 0; i < m; i++)
    {
        int u, v;
        scanf("%d %d", &u, &v);
        // 无向图， g[u][v] = g[v][u] = 1
        g[u][v] = 1;
        g[v][u] = 1;
    }

    dfs(s);

    if (cnt < n)
    {
        printf("\nNon-connected\n");
    }

    return 0;
}
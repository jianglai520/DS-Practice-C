//
// Created by Jianglai on 2026/12/3.
// 图的深度优先遍历

#include <stdio.h>
#define MAXN 1005

int g[MAXN][MAXN];
int visited[MAXN];
int n, m, s;
int cnt = 0;

void dfs(int u)
{
    visited[u] = 1;
    printf("%d ", u);
    cnt++;

    for (int v = 1; v <= n; v++)
    {
        if (visited[v] == 0 && g[u][v] == 1)
        {
            dfs(v);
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
//
// Created by Jianglai on 2026/12/4.
// 贪心 + 逐步扩张,每次从已连通块到未连通块的所有边中，选一条成本最低的边，逐步扩张


#include<stdio.h>

#define MAX_V 25
#define INF 999999  // 宏定义，代替无穷大（两个村庄之间没有路）
int graph[MAX_V][MAX_V];  // 邻接矩阵
int minCost[MAX_V];  // 记录每个未连通的村庄，连接到已连通块所需的最低成本
int parent[MAX_V];  // 记录产生上述最低成本时，是从哪个已连通的村庄连过来的
int visited[MAX_V]; // 标记村庄是否已经被纳入“已修通的连通块”

int main()
{
    int n, m;  // 村庄树木和拟修建的道路数
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n == 1) return 0;

    // 初始化邻接矩阵，默认全是 INF
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            graph[i][j] = INF;
        }
    }

    // 读取边信息
    for (int i = 0; i < m; i++)
    {
        int u, v, cost;
        scanf("%d %d %d", &u, &v, &cost);
        graph[u][v] = cost;
        graph[v][u] = cost; // 无向图，双向都要赋值
    }

    // 初始化 Prim 数组
    for (int i = 1; i <= n; i++)
    {
        minCost[i] = INF;  // 每个未连通的村庄到已连通块的最低成本
        visited[i] = 0;  // 一开始都没有被纳入“已经修通的连通块”
    }

    int startNode = 1;
    visited[startNode] = 1;  // 将结点1标记为已经访问（加入连通块）

    // 用结点1去更新它相邻结点的距离
    for (int i = 2; i <= n; i++)
    {
        if (graph[startNode][i] < INF)
        {
            minCost[i] = graph[startNode][i];  // 更新最短距离
            parent[i] = startNode;  // 记录是从结点1连过来
        }
    }

    // 主循环：n - 1次选边
    for (int i = 0; i < n - 1; i++)
    {
        int u = -1;
        int min = INF;

        for (int j = 2; j <= n; j++)  // 遍历所有村庄
        {
            if (!visited[j] && minCost[j] < min)  // 只看 “未访问”且“当前最优”
            {
                min = minCost[j];
                u = j;
            }
        }

        // 把 u（权值最小的未连通块） 纳入连通块并输出这条边
        visited[u] = 1;
        int p = parent[u];
        int v1 = u < p ? u : p;
        int v2 = u < p ? p : u;
        printf("%d, %d, %d\n", v1, v2, minCost[u]);

        // 用 u 去更新其他为访问村庄的最优方案
        for (int j = 2; j <= n; j++)
        {
            if (!visited[j] && graph[u][j] != INF && graph[u][j] < minCost[j])
            {
                minCost[j] = graph[u][j];
                parent[j] = u;
            }
        }
    }
}

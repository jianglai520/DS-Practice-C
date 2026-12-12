//
// Created by Jianglai on 2026/12/12.
//
#include <stdio.h>
#include <string.h>

#define MAXN 105
#define MAXM 10005

int N, M;
int u[MAXM], v[MAXM], w[MAXM];   // 边的三个属性
int indeg[MAXN];
int ve[MAXN], vl[MAXN];
int topo[MAXN], tcnt = 0;

int main() {
    scanf("%d %d", &N, &M);
    memset(indeg, 0, sizeof(indeg));
    memset(ve, 0, sizeof(ve));

    for (int i = 0; i < M; i++) {
        scanf("%d %d %d", &u[i], &v[i], &w[i]);
        indeg[v[i]]++;
    }

    // 拓扑排序 + 计算 ve（用邻接矩阵风格的遍历：每轮扫描所有边）
    int queue[MAXN], front = 0, rear = 0;
    for (int i = 1; i <= N; i++)
        if (indeg[i] == 0) queue[rear++] = i;

    while (front < rear) {
        int x = queue[front++];
        topo[tcnt++] = x;
        for (int i = 0; i < M; i++) {
            if (u[i] == x) {
                if (ve[x] + w[i] > ve[v[i]]) ve[v[i]] = ve[x] + w[i];
                if (--indeg[v[i]] == 0) queue[rear++] = v[i];
            }
        }
    }

    if (tcnt != N) { printf("0\n"); return 0; }   // 有环

    int total = 0;
    for (int i = 1; i <= N; i++) if (ve[i] > total) total = ve[i];

    for (int i = 1; i <= N; i++) vl[i] = total;

    // 逆拓扑序计算 vl
    for (int k = tcnt - 1; k >= 0; k--) {
        int x = topo[k];
        for (int i = 0; i < M; i++)
            if (u[i] == x && vl[v[i]] - w[i] < vl[x])
                vl[x] = vl[v[i]] - w[i];
    }

    // 输出总工期
    printf("%d\n", total);

    // 按起点升序、起点相同按输入逆序输出关键活动
    // 做法：对每个起点 x，从 M-1 到 0 倒着扫描，保证逆序
    for (int x = 1; x <= N; x++)
        for (int i = M - 1; i >= 0; i--)
            if (u[i] == x && ve[x] == vl[v[i]] - w[i])
                printf("%d->%d\n", x, v[i]);

    return 0;
}

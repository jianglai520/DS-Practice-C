//
// Created by Jianglai on 2026/11/29.
//

#include <stdio.h>

#define MAXN 15

int lc[MAXN], rc[MAXN], isChild[MAXN];

/* 读入并标记孩子，同时初始化（用 -1 填充） */
void readTree(int n) {
    for (int i = 0; i < n; i++) lc[i] = rc[i] = -1;   // 初始化
    for (int i = 0; i < n; i++) {
        char l[5], r[5];
        scanf("%s %s", l, r);
        if (l[0] != '-') { lc[i] = l[0] - '0'; isChild[lc[i]] = 1; }
        if (r[0] != '-') { rc[i] = r[0] - '0'; isChild[rc[i]] = 1; }
    }
}

int main(void) {
    int n, ans[MAXN], q[MAXN];
    scanf("%d", &n);

    readTree(n);

    // 找根
    int root = 0;
    while (isChild[root]) root++;

    // BFS 层序收集叶结点
    int head = 0, tail = 0, cnt = 0;
    q[tail++] = root;
    while (head < tail) {
        int cur = q[head++];
        if (lc[cur] == -1 && rc[cur] == -1) ans[cnt++] = cur;
        if (lc[cur] != -1) q[tail++] = lc[cur];
        if (rc[cur] != -1) q[tail++] = rc[cur];
    }

    // 输出
    for (int i = 0; i < cnt; i++)
        printf("%d%c", ans[i], i == cnt - 1 ? '\n' : ' ');

    return 0;
}
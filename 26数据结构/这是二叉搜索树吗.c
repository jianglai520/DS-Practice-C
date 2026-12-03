//
// Created by Jianglai on 2026/11/29.
//

#include <stdio.h>

int n;
int pre[1005];
int post[1005];
int postCnt;
int ok;

void dfs(int l, int r, int mirror) {
    if (l > r) return;
    int root = pre[l];
    int i;
    if (mirror == 0) {
        // BST: 左子树 < root, 右子树 >= root
        i = l + 1;
        while (i <= r && pre[i] < root) i++;
        // 检查右子树是否都 >= root
        int j = i;
        while (j <= r && pre[j] >= root) j++;
        if (j != r + 1) { ok = 0; return; }
        dfs(l + 1, i - 1, mirror);
        if (!ok) return;
        dfs(i, r, mirror);
        if (!ok) return;
    } else {
        // 镜像 BST: 左子树 >= root, 右子树 < root
        i = l + 1;
        while (i <= r && pre[i] >= root) i++;
        int j = i;
        while (j <= r && pre[j] < root) j++;
        if (j != r + 1) { ok = 0; return; }
        dfs(l + 1, i - 1, mirror);
        if (!ok) return;
        dfs(i, r, mirror);
        if (!ok) return;
    }
    post[postCnt++] = root;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &pre[i]);

    // 尝试 BST
    ok = 1; postCnt = 0;
    dfs(0, n - 1, 0);
    if (ok) {
        printf("YES\n");
        for (int i = 0; i < postCnt; i++) {
            if (i) printf(" ");
            printf("%d", post[i]);
        }
        printf("\n");
        return 0;
    }

    // 尝试镜像 BST
    ok = 1; postCnt = 0;
    dfs(0, n - 1, 1);
    if (ok) {
        printf("YES\n");
        for (int i = 0; i < postCnt; i++) {
            if (i) printf(" ");
            printf("%d", post[i]);
        }
        printf("\n");
        return 0;
    }

    printf("NO\n");
    return 0;
}

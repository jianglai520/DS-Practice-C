//
// Created by Jianglai on 2026/12/19.
//
#include<stdio.h>

#define MAXN 105

int a[MAXN];

// a[] 待排序数组；n：元素个数；div：当前要看的位
void radix_pass(int a[], int n, int div)
{
    int bucket[10][MAXN];  // 10个桶，编号为 0-9，每个桶最多能装 MAXN 个元素
    int cnt[10] = {0};  // 长度为10的计数器，cnt[d]表示第d号桶里现在有几个元素。

    // 分配
    for (int i = 0; i < n; i++)
    {
        int digit = (a[i] / div) % 10;
        // bucket[digit][cnt[digit]++] = a[i];
        bucket[digit][cnt[digit]] = a[i];
        cnt[digit] = cnt[digit] + 1;
    }


    // 收集
    int k = 0;
    for (int d = 0; d < 10; d++)
    {
        for (int j = 0; j < cnt[d]; j++)
        {
            a[k++] = bucket[d][j];
        }
    }
}

// 主函数
int main()
{
    // input
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    // 主循环：三轮排序 + 输出
    int div = 1;
    for (int round = 0; round < 3; round++)
    {
        radix_pass(a, n, div);

        for (int i = 0; i < n; i++)
        {
            printf("%d ", a[i]);
        }
        printf("\n");

        div *= 10;
    }

    return 0;
}
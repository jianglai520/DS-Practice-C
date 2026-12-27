//
// Created by Jianglai on 2026/12/26.
//

#include<stdio.h>
#include<stdlib.h>

#define H 200003

typedef struct N
{
    long long x;  // 手机号码
    int c;  // 通话次数
    struct N *n;   // 链地址法下一节点
} N;

N *t[H];   // 哈希桶数组，全局自动清零为 NULL

// 插入号码：已存在则次数加1，否则新建结点头插
void add(long long x)
{
    int h = x % H;  // 哈希函数：直接取模

    for (N *p = t[h]; p; p = p -> n)
    {
        if (p -> x == x)  // 相等说明这个号码已经存在
        {
            p -> c++;   // 次数 + 1
            return;
        }
    }

    N *q = malloc(sizeof(N));  // 新建结点
    q -> x = x;
    q -> c = 1;
    q -> n = t[h];
    t[h] = q;  // 头插（新节点成为链表第一个，原来的链表接在它的后面
}


int main()
{
    int n;
    scanf("%d", &n);

    while (n--)
    {
        long long a, b;
        scanf("%lld %lld", &a, &b);  // 读入一对号码
        add(a);
        add(b);
    }

    int m = 0;   // 最大通话次数
    int k = 0;  // 并列狂人次数
    long long r = 0;   // 最小狂人号码

    for (int i = 0; i < H; i++)  // 遍历所有桶
    {
        for (N *p = t[i]; p; p = p -> n)
        {
            if (p -> c > m)
            {
                m = p -> c;
                r = p -> x;
                k = 1;
            } else if (p -> c == m){
                k++;
                if (p -> x < r) r = p -> x;   // 并列取小号
            }
        }
    }

    printf("%lld %d", r, m);   // 输出号码与次数
    if (k > 1) printf(" %d", k);   // 并列时附加并列人数
    putchar('\n');

    return 0;
}

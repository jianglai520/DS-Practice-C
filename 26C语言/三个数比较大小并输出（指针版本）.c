//
// Created by Jianglai on 2026/9/28.
//
#include<stdio.h>

int max(int *x, int *y)
{
    if (*x > *y)
    {
        return *x;
    } else {return *y;}
}

int min(int *x, int *y)
{
    if (*x < *y)
    {
        return *x;
    } else {return *y;}
}

int main()
{
    int a, b, c;
    scanf("%d%d%d", &a, &b, &c);

    int min_bc = min(&b, &c);
    int max_bc = max(&b, &c);

    int min_num = min(&a, &min_bc);
    int max_num = max(&a, &max_bc);

    printf("%d %d %d", min_num, a + b + c - min_num - max_num, max_num);

    return 0;
}
//
// Created by Jianglai on 2026/12/13.
//
#include<stdio.h>

// 输入10个数
void input(int *arr, int n)
{
    printf("请输入%d个整数:\n", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }
}

// 处理：最小值与第一个交换，最大值与最后一个交换
void process(int *arr, int n)
{
    int *pMin = &arr[0];
    int *pMax = &arr[0];
    int temp;

    // 找最小值的位置
    for (int i = 1; i < n; i++)
    {
        if (arr[i] < *pMin)
        {
            pMin = &arr[i];
        }
    }

    // 最小值与第一个值交换
    temp = arr[0];
    arr[0] = *pMin;
    *pMin = temp;

    // 重新找最大值的位置
    pMax = &arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > *pMax)
        {
            pMax = &arr[i];
        }
    }

    // 最大值与最后一个数交换
    temp = arr[n - 1];
    arr[n - 1] = *pMax;
    *pMax = temp;
}

// 输出10个数
void output(int *arr, int n)
{
    printf("处理后的数组为: \n");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main()
{
    int arr[10];
    input(arr, 10);
    process(arr, 10);
    output(arr, 10);
    return 0;
}

//
// Created by Jianglai on 2026/12/13.
//

#include<stdio.h>

// 逆序排序函数（双指针方法）
// arr: 数组首地址, n: 元素个数
void reverse(int *arr, int n)
{
    int *left = arr;
    int *right = &arr[n - 1];

    while (left < right)
    {
        int temp = *left;
        *left = *right;
        *right = temp;

        left++;
        right--;
    }
}

int main(){
    int n;
    int arr[100];

    printf("请输入元素个数 n: \n");
    scanf("%d", &n);

    printf("请输入%d个数: \n", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    reverse(arr, n);

    printf("逆序排序结果为: \n");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

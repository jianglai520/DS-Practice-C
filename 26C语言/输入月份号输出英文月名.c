//
// Created by Jianglai on 2026/12/13.
//

#include<stdio.h>

int main()
{
    // 指针数组：每个元素是一个 char*，指向一个字符串常量
    char *months[] = {
        "January", "February", "March", "April",
        "May", "June", "July", "August",
        "September", "October", "November", "December"
    };

    int m;
    printf("请输入月份号（1-12）: \n");
    scanf("%d", &m);

    if (m >= 1 && m <= 12)
    {
        printf("%s\n", months[m - 1]);
    } else
    {
        printf("输入错误，月份号应该在1-12之间\n");
    }

    return 0;
}
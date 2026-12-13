//
// Created by Jianglai on 2026/12/13.
//

#include<stdio.h>

void copy_from_m(char *s, int m, char *t)
{
    char *p = s + (m - 1);
    char *q = t;

    while (*p != '\0')
    {
        *q = *p;
        p++;
        q++;
    }
    *q = '\0';
}

int main()
{
    char s[100], t[100];
    int m;

    printf("请输入字符串: \n");
    scanf("%s", s);
    printf("请输入起始位置: \n");
    scanf("%d", &m);

    copy_from_m(s, m, t);

    printf("从第%d个字符开始复制的结果: %s\n", m, t);
    return 0;
}


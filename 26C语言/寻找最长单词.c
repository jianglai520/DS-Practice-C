//
// Created by Jianglai on 2026/12/3.
//

#include<stdio.h>

void find_longest(char *str, int *pos, int *len)
{
    int i = 0, current_len = 0;
    *pos = 0;
    *len = 0;

    for (i = 0; ;i++)
    {
        if (str[i] != ' ' && str[i] != '\0')
        {
            current_len ++;
        } else
        {
            if (current_len > *len)
            {
                *len = current_len;
                *pos = i - current_len + 1;
            }
            current_len = 0;
            if (str[i] == '\0') break;
        }
    }
}

int main()
{
    char str[100];
    int pos, len;

    printf("请输入一个英文文字: \n");
    gets(str);

    find_longest(str, &pos, &len);

    printf("最长单词在%d字符处,长度为%d字符\n", pos, len);

    return 0;
}
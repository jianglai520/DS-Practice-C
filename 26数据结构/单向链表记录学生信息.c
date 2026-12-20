//
// Created by Jianglai on 2026/12/19.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct stu_info {
    char stu_num[10];
    char stu_name[8];
    char stu_sex[4];
    int  stu_score;
    struct stu_info *next;
};

typedef struct stu_info Stu;

/* 1. 插入：pos=0 表头前，pos=k 插在第k个之后，超长则表尾 */
void insertStu(Stu **head, int pos) {
    Stu *node = (Stu *)malloc(sizeof(Stu));
    printf("输入学号 姓名 性别 成绩: ");
    scanf("%s %s %s %d", node->stu_num, node->stu_name, node->stu_sex, &node->stu_score);
    node->next = NULL;

    if (pos == 0 || *head == NULL) {
        node->next = *head;
        *head = node;
        return;
    }
    Stu *prev = *head;
    for (int i = 1; i < pos && prev->next != NULL; i++)
        prev = prev->next;
    node->next = prev->next;
    prev->next = node;
}

/* 2. 按学号删除 */
void deleteStu(Stu **head, char *num) {
    Stu *cur = *head, *prev = NULL;
    while (cur && strcmp(cur->stu_num, num) != 0) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) { printf("未找到学号 %s\n", num); return; }
    if (!prev) *head = cur->next;
    else prev->next = cur->next;
    free(cur);
    printf("删除成功\n");
}

/* 3. 按学号查询 */
void queryByNum(Stu *head, char *num) {
    while (head) {
        if (strcmp(head->stu_num, num) == 0) {
            printf("学号:%s 姓名:%s 性别:%s 成绩:%d\n",
                   head->stu_num, head->stu_name, head->stu_sex, head->stu_score);
            return;
        }
        head = head->next;
    }
    printf("未找到学号 %s\n", num);
}

/* 打印全部（辅助查看） */
void printAll(Stu *head) {
    printf("--- 当前链表 ---\n");
    while (head) {
        printf("%s %s %s %d\n", head->stu_num, head->stu_name, head->stu_sex, head->stu_score);
        head = head->next;
    }
}

int main() {
    Stu *head = NULL;
    int choice, pos;
    char num[10];

    /* 初始化 4 个学生 */
    printf("初始化4个学生信息:\n");
    for (int i = 0; i < 4; i++) insertStu(&head, i);
    printAll(head);

    while (1) {
        printf("\n1-插入  2-删除  3-查询  0-退出\n请选择: ");
        scanf("%d", &choice);
        if (choice == 0) break;

        switch (choice) {
            case 1:
                printf("插入位置(0表头, k第k个后): ");
                scanf("%d", &pos);
                insertStu(&head, pos);
                printAll(head);
                break;
            case 2:
                printf("输入要删除的学号: ");
                scanf("%s", num);
                deleteStu(&head, num);
                printAll(head);
                break;
            case 3:
                printf("输入要查询的学号: ");
                scanf("%s", num);
                queryByNum(head, num);
                break;
            default:
                printf("无效选择\n");
        }
    }

    /* 释放链表 */
    while (head) {
        Stu *t = head->next;
        free(head);
        head = t;
    }
    printf("程序结束\n");
    return 0;
}


/*
 * singlelinkedlist.c —— 单链表的基本操作
 *
 * 配套笔记：SingleLinkedList_C_Learning.md（同目录）
 *
 * 编译（源文件是 UTF-8，MSVC 需要 /utf-8 才能正确识别中文）：
 *   Windows: cl /utf-8 /D_CRT_SECURE_NO_WARNINGS singlelinkedlist.c
 *   macOS:   clang -o singlelinkedlist singlelinkedlist.c
 *   Linux:   gcc  -o singlelinkedlist singlelinkedlist.c
 *
 * 2026-12-20 补齐实现。原文件是 0 字节空文件，内容按笔记整理并修正了笔记里的几处笔误：
 *   1. InsertPost_link 里 q 未 malloc 就写 q->data —— 补上 malloc
 *   2. reverse 用了全局 head，函数签名却是 linkedlist —— 统一用参数
 *   3. DelPostlonNext_Link 的 free(p) 在 if 外面，r->next 为空时 p 是野指针
 *   4. pur_LinkList 的 p=p->next 缩进错位，掉到内层循环外了
 *   5. 补 DestroyList / PrintList / Length，否则没有收尾和验证手段
 */

#include <stdio.h>
#include <stdlib.h>

typedef int DataType;

typedef struct Node
{
    DataType data;          /* 数据域 */
    struct Node *next;      /* 指针域 */
} Node, *PNode, *LinkList;

/* ---------------- 建立 ---------------- */

/* 创建带有头结点的空链表 */
LinkList SetNullList_Lind(void)
{
    LinkList head = (LinkList)malloc(sizeof(struct Node));
    if (head == NULL)
    {
        printf("allocate failure\n");
        return NULL;
    }
    head->next = NULL;
    return head;
}

int IsNull_Link(LinkList head)
{
    return head == NULL || head->next == NULL;
}

/* 头插法：输入顺序与链表顺序相反 */
void CreateList_Head(LinkList head)
{
    PNode p = NULL;
    DataType data;
    printf("请输入整型数据建立链表，以 -1 结束：\n");
    while (scanf("%d", &data) == 1 && data != -1)
    {
        p = (PNode)malloc(sizeof(struct Node));
        if (p == NULL) { printf("allocate failure\n"); return; }
        p->data = data;
        p->next = head->next;
        head->next = p;
    }
}

/* 尾插法：输入顺序与链表顺序相同 */
void CreateList_Tail(LinkList head)
{
    PNode p = NULL;
    PNode q = head;
    DataType data;
    printf("请输入整型数据建立链表，以 -1 结束：\n");
    while (scanf("%d", &data) == 1 && data != -1)
    {
        p = (PNode)malloc(sizeof(struct Node));
        if (p == NULL) { printf("allocate failure\n"); return; }
        p->data = data;
        p->next = NULL;
        q->next = p;
        q = p;
    }
}

/* ---------------- 查找 ---------------- */

/* 按值查找，返回首次命中结点的地址 */
PNode Locate_LinkTValue(LinkList linkedlist, DataType x)
{
    PNode p;
    if (linkedlist == NULL) return NULL;
    p = linkedlist->next;
    while (p != NULL && p->data != x)
        p = p->next;
    return p;
}

/* 按序号查找，i 从 1 开始 */
PNode Locate_LinkTNo(LinkList linkedlist, int i)
{
    PNode p;
    int count = 1;
    if (linkedlist == NULL || i < 1) return NULL;
    p = linkedlist->next;
    while (p != NULL && count != i)
    {
        p = p->next;
        count++;
    }
    return p;
}

int Length_Link(LinkList linkedlist)
{
    PNode p;
    int n = 0;
    if (linkedlist == NULL) return 0;
    p = linkedlist->next;
    while (p != NULL)
    {
        n++;
        p = p->next;
    }
    return n;
}

/* ---------------- 插入 ---------------- */

/* 在 p 之后插入值为 x 的结点 */
int InsertPost_link(LinkList linkedlist, PNode p, DataType x)
{
    PNode q;
    (void)linkedlist;   /* 单链表插入只需 p，保留参数与笔记签名一致 */
    if (p == NULL)
    {
        printf("out of space!\n");
        return 0;
    }
    q = (PNode)malloc(sizeof(struct Node));
    if (q == NULL) { printf("allocate failure\n"); return 0; }
    q->data = x;
    q->next = p->next;
    p->next = q;
    return 1;
}

/* 在 p 之前插入值为 x 的结点，需要先找到前驱 */
int InsertPre_link(LinkList linkedlist, PNode p, DataType x)
{
    PNode pre = linkedlist;
    PNode q = NULL;
    if (p == NULL || linkedlist == NULL)
    {
        printf("para failure!\n");
        return 0;
    }
    while (pre->next != NULL && pre->next != p)
        pre = pre->next;
    if (pre->next != p) return 0;   /* p 不在表里 */
    q = (PNode)malloc(sizeof(struct Node));
    if (q == NULL) { printf("allocate failure\n"); return 0; }
    q->data = x;
    q->next = p;
    pre->next = q;
    return 1;
}

/* ---------------- 删除 ---------------- */

/* 删除 r 的后继结点 */
void DelPostlonNext_Link(LinkList head, PNode r)
{
    PNode p;
    (void)head;   /* 签名保留 head 以与笔记一致，实际只用 r */
    if (head == NULL || r == NULL || r->next == NULL) return;
    p = r->next;
    r->next = p->next;
    free(p);
}

/* 删除 r 本身，需要找前驱 */
void DelPostlon_Link(LinkList head, PNode r)
{
    PNode pre = head;
    if (head == NULL || r == NULL) return;
    while (pre->next != NULL && pre->next != r)
        pre = pre->next;
    if (pre->next != r) return;     /* r 不在表里 */
    pre->next = r->next;
    free(r);
}

/* 删除第一个值等于 data 的结点 */
void DelValue_Link(LinkList head, DataType data)
{
    PNode p, beforeP;
    if (head == NULL) return;
    p = head->next;
    beforeP = head;
    while (p != NULL)
    {
        if (p->data == data)
        {
            beforeP->next = p->next;
            free(p);
            return;
        }
        beforeP = p;
        p = p->next;
    }
}

/* ---------------- 倒置 ---------------- */

/* 依次摘掉原表结点，头插到新表（就地逆置） */
void reverse(LinkList linkedlist)
{
    PNode p, q;
    if (linkedlist == NULL) return;
    p = linkedlist->next;
    linkedlist->next = NULL;
    while (p != NULL)
    {
        q = p;
        p = p->next;
        q->next = linkedlist->next;
        linkedlist->next = q;
    }
}

/* ---------------- 去重 ---------------- */

/* 每个值只留一个（保留第一次出现的那个） */
void pur_LinkList(LinkList linkedlist)
{
    PNode p, q, s;
    if (linkedlist == NULL) return;
    p = linkedlist->next;
    while (p != NULL)
    {
        s = p;
        q = p->next;
        while (q != NULL)
        {
            if (q->data == p->data)
            {
                s->next = q->next;
                free(q);
                q = s->next;
            }
            else
            {
                s = q;
                q = q->next;
            }
        }
        p = p->next;
    }
}

/* ---------------- 收尾 ---------------- */

void DestroyList(LinkList head)
{
    PNode p;
    if (head == NULL) return;
    while (head != NULL)
    {
        p = head->next;
        free(head);
        head = p;
    }
}

void PrintList(LinkList head)
{
    PNode p;
    if (head == NULL) { printf("NULL\n"); return; }
    p = head->next;
    if (p == NULL) { printf("(空表)\n"); return; }
    while (p != NULL)
    {
        printf("%d", p->data);
        p = p->next;
        if (p != NULL) printf(" -> ");
    }
    printf(" -> NULL\n");
}

/* ---------------- 演示 ---------------- */

int main(void)
{
    LinkList L;

    printf("=== 1. 头插法 ===\n");
    L = SetNullList_Lind();
    printf("空表? %s\n", IsNull_Link(L) ? "是" : "否");
    CreateList_Head(L);
    printf("表长 = %d，内容：", Length_Link(L));
    PrintList(L);

    printf("\n=== 2. 查找 ===\n");
    {
        PNode p = Locate_LinkTNo(L, 2);
        printf("第 2 个结点 = %d\n", p ? p->data : -1);
        p = Locate_LinkTValue(L, 3);
        printf("值 3 的位置 = %s\n", p ? "找到" : "没有");
    }

    printf("\n=== 3. 插入 ===\n");
    InsertPost_link(L, L->next, 99);
    printf("在首元结点后插 99：");
    PrintList(L);
    InsertPre_link(L, L->next, 88);
    printf("在首元结点前插 88：");
    PrintList(L);

    printf("\n=== 4. 删除 ===\n");
    DelValue_Link(L, 99);
    printf("删掉 99：");
    PrintList(L);
    DelPostlonNext_Link(L, L->next);
    printf("删掉首元结点的后继：");
    PrintList(L);

    printf("\n=== 5. 倒置 ===\n");
    reverse(L);
    printf("倒置后：");
    PrintList(L);

    printf("\n=== 6. 去重 ===\n");
    {
        LinkList D2 = SetNullList_Lind();
        PNode q = D2;
        int vals[] = { 1, 2, 2, 3, 3, 3, 4 };
        int i;
        for (i = 0; i < 7; i++)
        {
            q->next = (PNode)malloc(sizeof(struct Node));
            q = q->next;
            q->data = vals[i];
            q->next = NULL;
        }
        printf("去重前：");
        PrintList(D2);
        pur_LinkList(D2);
        printf("去重后：");
        PrintList(D2);
        DestroyList(D2);
    }

    DestroyList(L);
    printf("\n=== 全部完成，已释放 ===\n");
    return 0;
}
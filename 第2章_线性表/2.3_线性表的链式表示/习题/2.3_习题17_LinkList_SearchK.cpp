// ============================================================
// 文件：2.3_习题17_LinkList_SearchK.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 17 题（2009 统考真题）；答案见 2.3.8 答案与解析（P59）
// 内容：带头结点单链表（结点域 data、link）查找倒数第 k 个结点（Search_k，一趟扫描）
// 题目：已知一个带有表头结点的单链表，结点结构为 [data | link]，假设该链表只给出了头
//       指针 list，在不改变链表的前提下，请设计一个尽可能高效的算法，查找链表中倒数第
//       k 个位置上的结点（k 为正整数）。若查找成功，算法输出该结点的 data 域的值，并
//       返回 1；否则，只返回 0。
// 算法思想：定义两个指针变量 p 和 q，初始时均指向头结点的下一个结点（链表的第一个
//           结点），p 指针沿链表移动；当 p 指针移动到第 k 个结点时，q 指针开始与 p 指针
//           同步移动；当 p 指针移动到最后一个结点时，q 指针所指示结点为倒数第 k 个结点。
//           以上过程对链表仅进行一遍扫描。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;

typedef int ElemType;                       // 链表数据的类型定义
typedef struct LNode {                      // 链表结点的结构定义
    ElemType data;                          // 结点数据
    struct LNode *link;                     // 结点链接指针
} LNode, *LinkList;

int Search_k(LinkList list, int k) {
    LNode *p = list->link, *q = list->link; // 指针 p、q 指示第一个结点
    int count = 0;
    while (p != NULL) {                     // 遍历链表直到最后一个结点
        if (count < k) count++;             // 计数，若 count<k 只移动 p
        else q = q->link;                   // 之后让 p、q 同步移动
        p = p->link;
    }                                       // while
    if (count < k)
        return 0;                           // 查找失败返回 0
    else {
        printf("%d", q->data);              // 否则打印并返回 1
        return 1;
    }
}

// ---------- 测试辅助函数 ----------
LinkList CreateList(const ElemType a[], int n) {    // 尾插法建立带头结点的单链表
    LNode *L = (LNode *)malloc(sizeof(LNode));
    L->link = NULL;
    LNode *r = L;
    for (int i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = a[i];
        s->link = NULL;
        r->link = s;
        r = s;
    }
    return L;
}

void DestroyList(LinkList &L) {
    LNode *p = L;
    while (p != NULL) {
        LNode *q = p->link;
        free(p);
        p = q;
    }
    L = NULL;
}

int main() {
    ElemType a[] = {1, 2, 3, 4, 5, 6};
    LinkList list = CreateList(a, 6);
    cout << "链表：1 2 3 4 5 6" << endl;

    int k = 3;
    cout << "查找倒数第 " << k << " 个结点：data = ";
    int ret = Search_k(list, k);
    cout << "，返回值 = " << ret << endl;               // 输出 4，返回 1

    k = 1;
    cout << "查找倒数第 " << k << " 个结点：data = ";
    ret = Search_k(list, k);
    cout << "，返回值 = " << ret << endl;               // 输出 6，返回 1

    k = 7;
    cout << "查找倒数第 " << k << " 个结点（超过表长）：返回值 = "
         << Search_k(list, k) << "，无数据输出" << endl;    // 返回 0

    DestroyList(list);
    return 0;
}

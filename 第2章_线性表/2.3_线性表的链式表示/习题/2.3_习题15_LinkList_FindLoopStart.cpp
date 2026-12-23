// ============================================================
// 文件：2.3_习题15_LinkList_FindLoopStart.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 15 题；答案见 2.3.8 答案与解析（P57-P58）
// 内容：快慢指针法判断单链表是否有环，并求环的入口点（FindLoopStart）
// 题目：单链表有环，是指单链表的最后一个结点的指针指向了链表中的某个结点（通常单链表
//       的后一个结点的指针域是空的）。试编写算法判断单链表是否存在环。
// 算法思想：设置快慢两个指针分别为 fast 和 slow，最初都指向链表头 head。slow 每次走一步，
//           fast 每次走两步。若有环，则 fast 一定先进入环，而 slow 后进入环。两个指针都
//           进入环后，经过若干操作后两个指针定能在环上相遇。相遇后，设置两个指针，一个
//           指向 head，另一个指向相遇点，两个指针同步移动（均一次走一步），相遇点即入口点。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

LNode *FindLoopStart(LNode *head) {
    LNode *fast = head, *slow = head;       // 设置快慢两个指针
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;                  // 每次走一步
        fast = fast->next->next;            // 每次走两步
        if (slow == fast) break;            // 相遇
    }
    if (fast == NULL || fast->next == NULL)
        return NULL;                        // 没有环，返回 NULL
    LNode *p1 = head, *p2 = slow;           // 分别指向开始点、相遇点
    while (p1 != p2) {
        p1 = p1->next;
        p2 = p2->next;
    }
    return p1;                              // 返回入口点
}

// ---------- 测试辅助函数（不带头结点） ----------
LNode *NewNode(ElemType v) {
    LNode *s = (LNode *)malloc(sizeof(LNode));
    s->data = v;
    s->next = NULL;
    return s;
}

int main() {
    // 构造有环单链表：1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 3（入口点为 3）
    LNode *n1 = NewNode(1), *n2 = NewNode(2), *n3 = NewNode(3);
    LNode *n4 = NewNode(4), *n5 = NewNode(5), *n6 = NewNode(6);
    n1->next = n2; n2->next = n3; n3->next = n4;
    n4->next = n5; n5->next = n6; n6->next = n3;    // 尾结点指向结点 3，形成环

    LNode *entry = FindLoopStart(n1);
    if (entry != NULL)
        cout << "有环，环的入口点 data = " << entry->data << endl;   // 3
    else
        cout << "无环" << endl;

    // 构造无环单链表：10 -> 20 -> 30
    LNode *m1 = NewNode(10), *m2 = NewNode(20), *m3 = NewNode(30);
    m1->next = m2; m2->next = m3; m3->next = NULL;
    cout << "无环链表 FindLoopStart 返回："
         << (FindLoopStart(m1) == NULL ? "NULL（无环）" : "非空") << endl;

    // 释放（有环链表按环内结点各释放一次）
    free(n1); free(n2); free(n3); free(n4); free(n5); free(n6);
    free(m1); free(m2); free(m3);
    return 0;
}

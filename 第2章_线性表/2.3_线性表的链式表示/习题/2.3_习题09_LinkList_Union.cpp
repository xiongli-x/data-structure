// ============================================================
// 文件：2.3_习题09_LinkList_Union.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 09 题；答案见 2.3.8 答案与解析（P54-P55）
// 内容：求两个递增有序单链表（带头结点）所表示集合的交集，结果存于链表 la 中
// 题目：已知两个链表 A 和 B 分别表示两个集合，其元素递增排列，编制函数，求 A 与 B 的
//       交集，并存于 A 链表中。
// 算法思想：采用归并的思想，设置两个工作指针 pa 和 pb，对两个链表进行归并扫描，只有
//           同时出现在两集合中的元素才链接到结果表中且仅保留一个，其他的结点全部释放。
//           当一个链表遍历完毕后，释放另一个表中剩下的全部结点。
// 注：教材 P54 第 14 行印刷为 “else if (pa->data<pb->data) (”，括号应为 “{”，已修正。
// 时间复杂度：O(m+n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

LinkList Union(LinkList &la, LinkList &lb) {
    LNode *pa = la->next;                   // 设工作指针分别为 pa 和 pb
    LNode *pb = lb->next;
    LNode *u, *pc = la;                     // 结果表中当前合并结点的前驱指针 pc
    while (pa && pb) {
        if (pa->data == pb->data) {         // 交集并入结果表中
            pc->next = pa;                  // A 中结点链接到结果表
            pc = pa;
            pa = pa->next;
            u = pb;                         // B 中结点释放
            pb = pb->next;
            free(u);
        }
        else if (pa->data < pb->data) {     // 若 A 中当前结点值小于 B 中当前结点值
            u = pa;
            pa = pa->next;                  // 后移指针
            free(u);                        // 释放 A 中当前结点
        }
        else {                              // 若 B 中当前结点值小于 A 中当前结点值
            u = pb;
            pb = pb->next;                  // 后移指针
            free(u);                        // 释放 B 中当前结点
        }
    }                                       // while 结束
    while (pa) {                            // B 已遍历完，A 未完
        u = pa;
        pa = pa->next;
        free(u);                            // 释放 A 中剩余结点
    }
    while (pb) {                            // A 已遍历完，B 未完
        u = pb;
        pb = pb->next;
        free(u);                            // 释放 B 中剩余结点
    }
    pc->next = NULL;                        // 置结果链表尾指针为 NULL
    free(lb);                               // 释放 B 表的头结点
    return la;
}

// ---------- 测试辅助函数 ----------
LinkList CreateList(const ElemType a[], int n) {    // 尾插法建立带头结点的单链表
    LNode *L = (LNode *)malloc(sizeof(LNode));
    L->next = NULL;
    LNode *r = L;
    for (int i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = a[i];
        s->next = NULL;
        r->next = s;
        r = s;
    }
    return L;
}

void PrintList(const LinkList &L) {
    cout << "[";
    for (LNode *p = L->next; p != NULL; p = p->next) {
        if (p != L->next) cout << ", ";
        cout << p->data;
    }
    cout << "]" << endl;
}

void DestroyList(LinkList &L) {
    LNode *p = L;
    while (p != NULL) {
        LNode *q = p->next;
        free(p);
        p = q;
    }
    L = NULL;
}

int main() {
    ElemType a[] = {1, 2, 3, 4, 5};
    ElemType b[] = {2, 3, 5, 6, 7};
    LinkList la = CreateList(a, 5);
    LinkList lb = CreateList(b, 5);
    cout << "集合 A：";
    PrintList(la);
    cout << "集合 B：";
    PrintList(lb);

    la = Union(la, lb);                     // lb 的结点（含头结点）已在函数内释放
    cout << "A 与 B 的交集（存于 A）：";
    PrintList(la);                          // 2, 3, 5

    DestroyList(la);
    return 0;
}

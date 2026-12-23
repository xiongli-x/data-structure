// ============================================================
// 文件：2.3_习题04_LinkList_RangeDelete.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 04 题；答案见 2.3.8 答案与解析（P52）
// 内容：带头结点单链表中删除所有值介于 min 与 max 之间的结点
// 题目：设在一个带表头结点的单链表中，所有结点的元素值无序，试编写一个函数，删除表中
//       所有处于给定的两个值（作为函数参数给出）之间的元素（若存在）。
// 算法思想：因为链表是无序的，所以只能逐个结点进行检查，执行删除。
// 注：教材 P52 此函数中指针域写作 link，与本书 LNode 定义的 next 域不一致（印刷不一致），
//     已统一改为 next，算法不变。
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

void RangeDelete(LinkList &L, int min, int max) {
    LNode *pr = L, *p = L->next;            // p 是检测指针，pr 是其前驱
    while (p != NULL)
        if (p->data > min && p->data < max) {   // 寻找到被删结点，删除
            pr->next = p->next;
            free(p);
            p = pr->next;
        }
        else {                              // 否则继续寻找被删结点
            pr = p;
            p = p->next;
        }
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
    ElemType a[] = {5, 2, 9, 1, 7, 4, 3};
    LinkList L = CreateList(a, 7);
    cout << "原链表：";
    PrintList(L);

    RangeDelete(L, 2, 6);                   // 删除 (2, 6) 之间的元素 5、4、3
    cout << "删除 2 与 6 之间的元素后：";
    PrintList(L);

    DestroyList(L);
    return 0;
}

// ============================================================
// 文件：8.4_习题05_LinkList_SelectSort.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.4.3 本节试题精选
//      二、综合应用题 第 05 题；答案见 8.4.4 答案与解析（P361-P362）
// 题目：编写一个算法，在基于单链表表示的待排序关键字序列上进行简单选择排序。
// 算法思想：每趟在原始链表中摘下关键字最大的结点，把它插入结果链表的最前端。
//           在原始链表中摘下的关键字越来越小，在结果链表前端插入的关键字也越来越小，
//           因此最后形成的结果链表中的结点将按关键字非递减的顺序有序链接。
//           单链表 L 不带表头结点；指针 s 和 r 记忆最大结点和其前驱，p 为工作指针，
//           q 为其前驱。
// 时间复杂度：O(n²)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

typedef struct LinkNode {
    ElemType data;
    struct LinkNode *link;
} LinkNode, *LinkedList;

// 教材代码：对不带表头结点的单链表 L 执行简单选择排序
void selectSort(LinkedList &L) {
//对不带表头结点的单链表 L 执行简单选择排序
    LinkNode *h = L, *p, *q, *r, *s;
    L = NULL;
    while (h != NULL) {                         //持续扫描原链表
        p = s = h; q = r = NULL;
        //指针 s 和 r 记忆最大结点和其前驱；p 为工作指针，q 为其前驱
        while (p != NULL) {                     //扫描原链表寻找最大结点 s
            if (p->data > s->data) { s = p; r = q; }  //找到更大的，记忆它和它的前驱
            q = p; p = p->link;                 //继续寻找
        }
        if (s == h)
            h = h->link;                        //最大结点在原链表前端
        else
            r->link = s->link;                  //最大结点在原链表表内
        s->link = L; L = s;                     //结点 s 插入结果链表前端
    }
}

// 辅助函数：尾插法建立不带表头结点的单链表
LinkedList CreateList(const ElemType a[], int n) {
    LinkNode *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        LinkNode *s = new LinkNode;
        s->data = a[i];
        s->link = NULL;
        if (head == NULL)
            head = tail = s;
        else {
            tail->link = s;
            tail = s;
        }
    }
    return head;
}

void PrintList(LinkedList L) {
    if (L == NULL) { cout << "(空表)" << endl; return; }
    for (LinkNode *p = L; p != NULL; p = p->link) {
        cout << p->data;
        if (p->link != NULL) cout << " -> ";
    }
    cout << endl;
}

int main() {
    ElemType a[] = {53, 17, 78, 9, 45, 65, 87, 32};
    int n = sizeof(a) / sizeof(a[0]);
    LinkedList L = CreateList(a, n);

    cout << "原单链表：";
    PrintList(L);

    selectSort(L);

    cout << "简单选择排序后：";
    PrintList(L);

    // 只有一个结点的边界情况
    ElemType b[] = {42};
    LinkedList L2 = CreateList(b, 1);
    cout << "单结点链表排序前：";
    PrintList(L2);
    selectSort(L2);
    cout << "单结点链表排序后：";
    PrintList(L2);
    return 0;
}

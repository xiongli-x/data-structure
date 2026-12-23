// ============================================================
// 文件：2.3_习题08_LinkList_GetCommon.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 08 题；答案见 2.3.8 答案与解析（P53-P54）
// 内容：由两个递增有序单链表（带头结点）的公共元素产生单链表 C（不破坏 A、B 的结点）
// 题目：设 A 和 B 是两个单链表（带头结点），其中元素递增有序，设计一个算法从 A 和 B 中
//       的公共元素产生单链表 C，要求不破坏 A、B 的结点。
// 算法思想：表 A、B 都有序，可从第一个元素起依次比较 A、B 两表的元素，若元素值不等，
//           则值小的指针往后移，若元素值相等，则创建一个值等于两结点的元素值的新结点，
//           使用尾插法插入到新的链表中，并将两个原表指针后移一位，直到其中一个链表
//           遍历到表尾。
// 时间复杂度：O(m+n)    空间复杂度：O(min(m,n))
// 注：教材 P54 函数为 void Get_Common(...)，结果链表 C 为函数内局部变量、外部无法观察；
//     为便于 main 输出核对，仅把返回类型改为 LinkList 并在末尾 return C，核心算法未改动。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

LinkList Get_Common(LinkList A, LinkList B) {
    LNode *p = A->next, *q = B->next, *r, *s;
    LinkList C = (LinkList)malloc(sizeof(LNode));   // 建立表 C
    r = C;                                          // r 始终指向 C 的尾结点
    while (p != NULL && q != NULL) {                // 循环跳出条件
        if (p->data < q->data)
            p = p->next;                            // 若 A 的当前元素较小，后移指针
        else if (p->data > q->data)
            q = q->next;                            // 若 B 的当前元素较小，后移指针
        else {                                      // 找到公共元素结点
            s = (LNode *)malloc(sizeof(LNode));
            s->data = p->data;                      // 复制产生结点 *s
            r->next = s;                            // 将 *s 链接到 C 上（尾插法）
            r = s;
            p = p->next;                            // 表 A 和 B 继续向后扫描
            q = q->next;
        }
    }
    r->next = NULL;                                 // 置 C 尾结点指针为空
    return C;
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
    ElemType a[] = {1, 3, 5, 7, 9};
    ElemType b[] = {2, 3, 4, 7, 9, 11};
    LinkList A = CreateList(a, 5);
    LinkList B = CreateList(b, 6);
    cout << "表 A：";
    PrintList(A);
    cout << "表 B：";
    PrintList(B);

    LinkList C = Get_Common(A, B);
    cout << "公共元素表 C：";
    PrintList(C);                           // 3, 7, 9

    cout << "A 是否被破坏：";
    PrintList(A);

    DestroyList(A);
    DestroyList(B);
    DestroyList(C);
    return 0;
}

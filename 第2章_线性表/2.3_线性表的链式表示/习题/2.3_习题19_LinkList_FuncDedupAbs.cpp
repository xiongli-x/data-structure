// ============================================================
// 文件：2.3_习题19_LinkList_FuncDedupAbs.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 19 题（2015 统考真题）；答案见 2.3.8 答案与解析（P60-P61）
// 内容：单链表（结点域 data、link，|data|<=n）删除绝对值重复的结点，仅保留首次出现的（func）
// 题目：用单链表保存 m 个整数，结点的结构为 [data|link]，且 |data|<=n（n 为正整数）。
//       现要求设计一个时间上尽可能高效的算法，对于链表中 data 的绝对值相等的结点，
//       仅保留第一次出现的结点而删除其余绝对值相等的结点。
// 算法思想：用空间换时间。使用辅助数组记录链表中已出现的数值，只需对链表进行一趟扫描。
//           因为 |data|<=n，故辅助数组 q 的大小为 n+1，各元素初值均为 0。依次扫描链表中
//           的各结点，同时检查 q[|data|] 的值，若为 0 则保留该结点，并令 q[|data|]=1；
//           否则将该结点从链表中删除。
// 时间复杂度：O(m)    空间复杂度：O(n)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef struct node {
    int data;
    struct node *link;
} NODE;
typedef NODE *PNODE;

void func(PNODE h, int n) {
    PNODE p = h, r;
    int *q, m;
    q = (int *)malloc(sizeof(int) * (n + 1));   // 申请 n+1 个位置的辅助空间
    for (int i = 0; i < n + 1; i++)             // 数组元素初值置 0
        *(q + i) = 0;
    while (p->link != NULL) {
        m = p->link->data > 0 ? p->link->data : -p->link->data;
        if (*(q + m) == 0) {                    // 判断该结点的 data 是否已出现过
            *(q + m) = 1;                       // 首次出现
            p = p->link;                        // 保留
        }
        else {                                  // 重复出现
            r = p->link;
            p->link = r->link;
            free(r);                            // 删除
        }
    }
    free(q);
}

// ---------- 测试辅助函数 ----------
PNODE NewNode(int v) {
    PNODE s = (PNODE)malloc(sizeof(NODE));
    s->data = v;
    s->link = NULL;
    return s;
}

PNODE CreateList(const int a[], int m) {    // 建立带头结点的单链表
    PNODE h = (PNODE)malloc(sizeof(NODE));
    h->link = NULL;
    PNODE r = h;
    for (int i = 0; i < m; i++) {
        PNODE s = NewNode(a[i]);
        r->link = s;
        r = s;
    }
    return h;
}

void PrintList(PNODE h) {
    cout << "[";
    for (PNODE p = h->link; p != NULL; p = p->link) {
        if (p != h->link) cout << ", ";
        cout << p->data;
    }
    cout << "]" << endl;
}

void DestroyList(PNODE &h) {
    PNODE p = h;
    while (p != NULL) {
        PNODE q = p->link;
        free(p);
        p = q;
    }
    h = NULL;
}

int main() {
    int a[] = {21, -15, 15, -7, 7, -21, -15, 15};
    PNODE h = CreateList(a, 8);
    cout << "原链表：";
    PrintList(h);

    func(h, 30);                            // 辅助数组大小 n+1 = 31（各 |data| <= 30）
    cout << "删除绝对值重复的结点后：";
    PrintList(h);                           // 21, -15, -7

    DestroyList(h);
    return 0;
}

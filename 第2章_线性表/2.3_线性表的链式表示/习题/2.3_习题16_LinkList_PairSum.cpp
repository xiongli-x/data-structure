// ============================================================
// 文件：2.3_习题16_LinkList_PairSum.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 16 题；答案见 2.3.8 答案与解析（P58-P59）
// 内容：不带头结点单链表的“最大孪生和”（PairSum：快慢指针找中点 + 后半段逆置）
// 题目：设有一个长度 n（n 为偶数）的不带头结点的单链表，且结点值都大于 0，设计算法求
//       这个单链表的最大孪生和。孪生和定义为一个结点值与其孪生结点值之和，对于第 i 个
//       结点（从 0 开始），其孪生结点为第 n-i-1 个结点。
// 算法思想：设置快、慢两个指针分别为 fast 和 slow，初始时 slow 指向 L（第一个结点），
//           fast 指向 L->next（第二个结点），之后 slow 每次走一步，fast 每次走两步。
//           当 fast 指向表尾时，slow 正好指向链表前半部分的最后一个结点。将链表的后半
//           部分逆置，然后设置两个指针分别指向链表前半部分和后半部分的首结点，在遍历
//           过程中计算两个指针所指结点的元素之和，并维护最大值。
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

int PairSum(LinkList L) {
    LNode *fast = L->next, *slow = L;       // 利用快慢双指针找到链表的中间点
    while (fast != NULL && fast->next != NULL) {
        fast = fast->next->next;            // 快指针每次走两步
        slow = slow->next;                  // 慢指针每次走一步
    }
    LNode *newHead = NULL, *p = slow->next, *tmp;
    while (p != NULL) {                     // 反转链表后半部分的元素，采用头插法
        tmp = p->next;                      // p 指向当前待插入结点，令 tmp 指向其下一结点
        p->next = newHead;                  // 将 p 所指结点插入到新链表的首结点之前
        newHead = p;                        // newHead 指向刚才新插入的结点，作为新的首结点
        p = tmp;                            // 当前待处理结点变为下一结点
    }
    int mx = 0; p = L;
    LNode *q = newHead;
    while (q != NULL) {                     // 用 p 和 q 分别遍历两个链表
        if ((p->data + q->data) > mx)       // 用 mx 记录最大值
            mx = p->data + q->data;
        p = p->next;
        q = q->next;
    }
    return mx;
}

// ---------- 测试辅助函数（不带头结点） ----------
LinkList CreateListNoHead(const ElemType a[], int n) {
    LNode *head = NULL, *r = NULL;
    for (int i = 0; i < n; i++) {
        LNode *s = (LNode *)malloc(sizeof(LNode));
        s->data = a[i];
        s->next = NULL;
        if (head == NULL) head = s;
        else r->next = s;
        r = s;
    }
    return head;
}

void PrintListNoHead(LinkList L) {
    cout << "[";
    for (LNode *p = L; p != NULL; p = p->next) {
        if (p != L) cout << ", ";
        cout << p->data;
    }
    cout << "]" << endl;
}

void FreeNodes(LinkList L) {                // 逐个释放（后半段逆置后原 next 链可能断开，故用遍历）
    while (L != NULL) {
        LNode *q = L->next;
        free(L);
        L = q;
    }
}

int main() {
    // 例1：{1, 2, 3, 4, 5, 8}，孪生和 1+8=9, 2+5=7, 3+4=7，最大为 9
    ElemType a1[] = {1, 2, 3, 4, 5, 8};
    LinkList L1 = CreateListNoHead(a1, 6);
    cout << "单链表 L1：";
    PrintListNoHead(L1);
    cout << "最大孪生和 = " << PairSum(L1) << endl;     // 9

    // 例2：{4, 2, 9, 1, 7, 3}，孪生和 4+3=7, 2+7=9, 9+1=10，最大为 10
    ElemType a2[] = {4, 2, 9, 1, 7, 3};
    LinkList L2 = CreateListNoHead(a2, 6);
    cout << "单链表 L2：";
    PrintListNoHead(L2);
    cout << "最大孪生和 = " << PairSum(L2) << endl;     // 10

    // 例3：{1, 2, 3, 4}，孪生和 1+4=5, 2+3=5，最大为 5
    ElemType a3[] = {1, 2, 3, 4};
    LinkList L3 = CreateListNoHead(a3, 4);
    cout << "单链表 L3：";
    PrintListNoHead(L3);
    cout << "最大孪生和 = " << PairSum(L3) << endl;     // 5

    FreeNodes(L1);
    FreeNodes(L2);
    FreeNodes(L3);
    return 0;
}

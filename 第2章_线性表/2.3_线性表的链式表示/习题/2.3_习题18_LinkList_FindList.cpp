// ============================================================
// 文件：2.3_习题18_LinkList_FindList.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.7 本节试题精选
//      二、综合应用题 第 18 题（2012 统考真题）；答案见 2.3.8 答案与解析（P59-P60）
// 内容：带头结点单链表（字符结点 SNode）求两个链表共同后缀的起始位置（listlen、find_list）
// 题目：假定采用带头结点的单链表保存单词，当两个单词有相同的后缀时，可共享相同的后缀
//       存储空间。设 str1 和 str2 分别指向两个单词所在单链表的头结点，链表结点结构为
//       [data | next]，请设计一个时间上尽可能高效的算法，找出由 str1 和 str2 所指向两个
//       链表共同后缀的起始位置。
// 算法思想：分别求出两个链表的长度 m 和 n；将两个链表以表尾对齐：令指针 p、q 分别指向
//           str1 和 str2 的头结点，若 m>=n，则使 p 指向链表中的第 m-n+1 个结点；若 m<n，
//           则使 q 指向链表中的第 n-m+1 个结点，即使指针 p 和 q 所指的结点到表尾的长度
//           相等。反复将 p 和 q 同步向后移动，并判断它们是否指向同一结点，该点即为
//           共同后缀的起始地址。
// 时间复杂度：O(len1+len2) 或 O(max(len1,len2))    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef struct Node {
    char data;
    struct Node *next;
} SNode;

/*求链表长度的函数*/
int listlen(SNode *head) {
    int len = 0;
    while (head->next != NULL) {
        len++;
        head = head->next;
    }
    return len;
}

/*找出共同后缀的起始地址*/
SNode *find_list(SNode *str1, SNode *str2) {
    int m, n;
    SNode *p, *q;
    m = listlen(str1);                      // 求 str1 的长度，O(m)
    n = listlen(str2);                      // 求 str2 的长度，O(n)
    for (p = str1; m > n; m--)              // 若 m>n，使 p 指向链表中的第 m-n+1 个结点
        p = p->next;
    for (q = str2; m < n; n--)              // 若 m<n，使 q 指向链表中的第 n-m+1 个结点
        q = q->next;
    while (p->next != NULL && p->next != q->next) { // 查找共同后缀的起始地址
        p = p->next;                        // 两个指针同步向后移动
        q = q->next;
    }
    return p->next;                         // 返回共同后缀的起始地址
}

// ---------- 测试辅助函数 ----------
SNode *NewCharNode(char c) {
    SNode *s = (SNode *)malloc(sizeof(SNode));
    s->data = c;
    s->next = NULL;
    return s;
}

int main() {
    // 共享后缀 "ing"：str1 = "loading"，str2 = "being"
    SNode *si = NewCharNode('i');
    SNode *sn = NewCharNode('n');
    SNode *sg = NewCharNode('g');
    si->next = sn;
    sn->next = sg;
    sg->next = NULL;

    // str1: 头结点 -> l -> o -> a -> d -> i -> n -> g
    SNode *head1 = NewCharNode('\0');
    SNode *l = NewCharNode('l'), *o = NewCharNode('o');
    SNode *a = NewCharNode('a'), *d = NewCharNode('d');
    head1->next = l; l->next = o; o->next = a; a->next = d; d->next = si;

    // str2: 头结点 -> b -> e -> i -> n -> g
    SNode *head2 = NewCharNode('\0');
    SNode *b = NewCharNode('b'), *e = NewCharNode('e');
    head2->next = b; b->next = e; e->next = si;

    cout << "str1 = loading（长度 " << listlen(head1) << "）" << endl;
    cout << "str2 = being（长度 " << listlen(head2) << "）" << endl;

    SNode *p = find_list(head1, head2);
    cout << "共同后缀的起始结点为字符 '" << p->data << "'，共同后缀为：";
    for (SNode *t = p; t != NULL; t = t->next)
        cout << t->data;
    cout << endl;                           // i n g

    // 释放（后缀结点为两表共享，只释放一次）
    free(head1); free(l); free(o); free(a); free(d);
    free(head2); free(b); free(e);
    free(si); free(sn); free(sg);
    return 0;
}

// ============================================================
// 文件：3.1_习题04_LinkList_CenterSymmetry.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.4 本节试题精选
//       二、综合应用题 第 04 题；答案见 3.1.5 答案与解析（P74-P75）
// 题目：设单链表的表头指针为 L，结点结构由 data 和 next 两个域构成，其中 data 域为
//       字符型。设计算法判断该链表的全部 n 个字符是否中心对称。例如，xyx、xyyx 都是
//       中心对称的。
// 算法思想：使用栈来判断链表中的数据是否中心对称。让链表的前一半元素依次入栈。在处理
//           链表的后一半元素时，当访问到链表的一个元素后，就从栈中弹出一个元素，对两个
//           元素进行比较，若相等，则将链表中的下一个元素与栈中再弹出的元素进行比较，
//           直至链表到尾。这时若栈是空栈，则得出链表中心对称的结论；否则，当链表中的
//           一个元素与栈中弹出元素不等时，结论为链表非中心对称，结束算法的执行。
// 时间复杂度：O(n)   空间复杂度：O(n)（使用长度为 n/2 的字符栈）
// 注：教材 P74 代码中 “char s[n/2];” 为变长数组（VLA），MSVC 不支持，
//     已改为定长数组 “char s[MaxSize/2];”，算法不变。
// ============================================================
#include <iostream>
using namespace std;

typedef char ElemType;

#define MaxSize 100

typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

// 教材代码：判断带头结点的单链表 L（共 n 个字符）是否中心对称，是返回 1，否则返回 0
int dc(LinkList L, int n) {
    int i;
    char s[MaxSize / 2];                    //s 字符栈（原书为 char s[n/2];）
    LNode *p = L->next;                     //工作指针 p，指向待处理的当前元素
    for (i = 0; i < n / 2; i++) {           //链表前一半元素入栈
        s[i] = p->data;
        p = p->next;
    }
    i--;                                    //恢复最后的 i 值
    if (n % 2 == 1)                         //若 n 是奇数，后移过中心结点
        p = p->next;
    while (p != NULL && s[i] == p->data) {  //检测是否中心对称
        i--;                                //i 充当栈顶指针
        p = p->next;
    }
    if (i == -1)                            //栈为空栈
        return 1;                           //链表中心对称
    else
        return 0;                           //链表中心不对称
}

// 辅助函数：用字符串 str 构造带头结点的单链表（尾插法），返回头指针
LinkList CreateList(const char *str) {
    LNode *L = new LNode;
    L->next = NULL;
    LNode *r = L;
    for (int i = 0; str[i] != '\0'; i++) {
        LNode *p = new LNode;
        p->data = str[i];
        p->next = NULL;
        r->next = p;
        r = p;
    }
    return L;
}

// 辅助函数：求链表长度
int Length(LinkList L) {
    int n = 0;
    for (LNode *p = L->next; p != NULL; p = p->next)
        n++;
    return n;
}

// 辅助函数：释放链表
void DestroyList(LinkList &L) {
    while (L != NULL) {
        LNode *p = L;
        L = L->next;
        delete p;
    }
}

int main() {
    const char *tests[] = {"xyx", "xyyx", "abccba", "abcd", "abcda", "a"};
    int cnt = sizeof(tests) / sizeof(tests[0]);
    for (int t = 0; t < cnt; t++) {
        LinkList L = CreateList(tests[t]);
        int n = Length(L);
        int r = dc(L, n);
        cout << "链表 \"" << tests[t] << "\"（n = " << n << "）：dc 返回 " << r
             << "（" << (r == 1 ? "中心对称" : "非中心对称") << "）" << endl;
        DestroyList(L);
    }
    return 0;
}

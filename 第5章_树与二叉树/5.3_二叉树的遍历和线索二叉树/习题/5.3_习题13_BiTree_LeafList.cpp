// ============================================================
// 文件：5.3_习题13_BiTree_LeafList.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 13 题；答案见 5.3.4 答案与解析（P164-P165）
// 题目：设计一个算法将二叉树的叶结点按从左到右的顺序连成一个单链表，表头指针为
//       head。二叉树按二叉链表方式存储，链接时用叶结点的右指针域来存放单链表指针。
// 算法思想：通常使用的先序、中序和后序遍历对于叶结点的访问顺序都是从左到右，这里
//           选择中序递归遍历。设置前驱结点指针 pre，初始为空。第一个叶结点由指针
//           head 指向，遍历到叶结点时，就将它前驱的 rchild 指针指向它，最后一个
//           叶结点的 rchild 为空。
// 时间复杂度：O(n)    空间复杂度：O(n)（栈空间）
// 注：教材中 LinkedList 类型未定义，此处补 `typedef BiTNode *LinkedList;`。
// ============================================================
#include <cstdlib>
#include <iostream>
using namespace std;

typedef char ElemType;

typedef struct BiTNode {
    ElemType data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

typedef BiTNode *LinkedList;                // 单链表结点指针类型（教材未给定义，此处补齐）

LinkedList head, pre = NULL;                // 全局变量

// 教材代码：中序遍历，将叶结点按从左到右顺序连成单链表，返回表头
LinkedList InOrder(BiTree bt) {
    if (bt) {
        InOrder(bt->lchild);                // 中序遍历左子树
        if (bt->lchild == NULL && bt->rchild == NULL)   // 叶结点
            if (pre == NULL) {              // 处理第一个叶结点
                head = bt;
                pre = bt;
            } else {
                pre->rchild = bt;           // 将叶结点链入链表
                pre = bt;
            }
        InOrder(bt->rchild);                // 中序遍历右子树
        pre->rchild = NULL;                 // 设置链表尾
    }
    return head;
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
BiTree BuildTree(const char *str, int &idx) {
    char c = str[idx++];
    if (c == '#' || c == '\0')
        return NULL;
    BiTree p = (BiTree)malloc(sizeof(BiTNode));
    p->data = c;
    p->lchild = BuildTree(str, idx);
    p->rchild = BuildTree(str, idx);
    return p;
}
BiTree BuildTree(const char *str) {
    int idx = 0;
    return BuildTree(str, idx);
}
// 沿叶结点单链表的 rchild 依次打印
void ShowLeafList(LinkedList h) {
    cout << "[";
    LinkedList p = h;
    while (p != NULL) {
        cout << p->data;
        if (p->rchild != NULL)
            cout << ", ";
        p = p->rchild;
    }
    cout << "]" << endl;
}

int main() {
    // 满二叉树：        A
    //                 /   \
    //                B     C
    //               / \   / \
    //              D   E F   G
    // 先序 ABD##E##CF##G##；叶结点从左到右：D E F G
    BiTree T1 = BuildTree("ABD##E##CF##G##");
    LinkedList L1 = InOrder(T1);
    cout << "二叉树 A(B(D,E),C(F,G)) 的叶结点单链表：";
    ShowLeafList(L1);                       // 期望 [D, E, F, G]
    cout << "（期望 [D, E, F, G]，表头 head = " << (L1 ? L1->data : '#') << "）" << endl;

    // 第二棵树：      A
    //               / \
    //              B   C
    //             /   / \
    //            D   E   F
    // 先序 ABD##CE##F##；叶结点从左到右：D E F
    head = NULL;
    pre = NULL;                             // 重置全局变量
    BiTree T2 = BuildTree("ABD##CE##F##");
    LinkedList L2 = InOrder(T2);
    cout << "二叉树 A(B(D),C(E,F)) 的叶结点单链表：";
    ShowLeafList(L2);                       // 期望 [D, E, F]
    cout << "（期望 [D, E, F]）" << endl;
    return 0;
}

// ============================================================
// 文件：7.3_习题08_BST_MinMaxKey.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.4 本节试题精选
//       二、综合应用题 第 08 题；答案见 7.3.5 答案与解析（P303）
// 内容：求二叉排序树中最小和最大的关键字 MinKey、MaxKey
// 题目：设计一个算法，求出给定二叉排序树中最小和最大的关键字。
// 算法思想：在一棵二叉排序树中，最左下结点即关键字最小的结点，最右下结点
//           即关键字最大的结点，本算法只要找出这两个结点即可，而不需要比较
//           关键字。MinKey 沿左指针一直走到头，MaxKey 沿右指针一直走到头。
// 时间复杂度：O(h)，h 为树高（最坏 O(n)）    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;
typedef ElemType KeyType;

typedef struct BSTNode {
    ElemType data;
    struct BSTNode *lchild, *rchild;
} BSTNode, *BiTree;

// 教材代码：求二叉排序树 bt 中最小关键字
KeyType MinKey(BSTNode *bt){
    while(bt->lchild!=NULL)
        bt=bt->lchild;
    return bt->data;
}

// 教材代码：求二叉排序树 bt 中最大关键字
KeyType MaxKey(BSTNode *bt){
//求出二叉排序树中最大关键字结点
    while(bt->rchild!=NULL)
        bt=bt->rchild;
    return bt->data;
}

// 辅助：建立新结点
BSTNode *NewNode(ElemType x) {
    BSTNode *p = (BSTNode *)malloc(sizeof(BSTNode));
    p->data = x;
    p->lchild = p->rchild = NULL;
    return p;
}

// 辅助：按二叉排序树规则插入
BSTNode *Insert(BSTNode *T, ElemType x) {
    if (T == NULL) return NewNode(x);
    if (x < T->data) T->lchild = Insert(T->lchild, x);
    else if (x > T->data) T->rchild = Insert(T->rchild, x);
    return T;
}

int main() {
    // 情形 1：依次插入 45, 24, 53, 12, 37, 93
    ElemType a[] = {45, 24, 53, 12, 37, 93};
    BiTree T = NULL;
    for (int i = 0; i < 6; i++) T = Insert(T, a[i]);
    cout << "二叉排序树（45,24,53,12,37,93）：最小关键字 MinKey = " << MinKey(T)
         << "，最大关键字 MaxKey = " << MaxKey(T) << "（期望 12 和 93）" << endl;

    // 情形 2：按图 7.6 依次插入 45, 24, 53, 12
    BiTree T2 = NULL;
    ElemType b[] = {45, 24, 53, 12};
    for (int i = 0; i < 4; i++) T2 = Insert(T2, b[i]);
    cout << "二叉排序树（45,24,53,12）：最小关键字 MinKey = " << MinKey(T2)
         << "，最大关键字 MaxKey = " << MaxKey(T2) << "（期望 12 和 53）" << endl;

    // 情形 3：只有一个根结点
    BiTree T3 = NewNode(88);
    cout << "只有根结点 88：MinKey = " << MinKey(T3) << "，MaxKey = " << MaxKey(T3) << endl;
    return 0;
}

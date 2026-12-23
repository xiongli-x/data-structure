// ============================================================
// 文件：7.3_习题09_BST_OutPut.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.4 本节试题精选
//       二、综合应用题 第 09 题；答案见 7.3.5 答案与解析（P304）
// 内容：从大到小输出二叉排序树中所有值不小于 k 的关键字 OutPut
// 题目：设计一个算法，从大到小输出二叉排序树中所有值不小于 k 的关键字。
// 算法思想：由二叉排序树的性质可知，右子树中所有结点的值均大于根结点值，
//           左子树中所有结点的值均小于根结点值。为了从大到小输出，先遍历
//           右子树，再访问根结点，后遍历左子树（即“右-根-左”的逆中序遍历），
//           仅当结点值 >= k 时输出。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高（递归工作栈）
// ============================================================
#include <iostream>
#include <cstdlib>
#include <cstdio>
using namespace std;

typedef int ElemType;
typedef ElemType KeyType;

typedef struct BSTNode {
    ElemType data;
    struct BSTNode *lchild, *rchild;
} BSTNode, *BiTree;

// 教材代码：从大到小输出二叉排序树 bt 中所有值不小于 k 的关键字
void OutPut(BSTNode *bt,KeyType k)
{//本算法从大到小输出二叉排序树中所有值不小于 k 的关键字
    if(bt==NULL)
        return;
    if(bt->rchild!=NULL)
        OutPut(bt->rchild,k);           //递归输出右子树结点
    if(bt->data>=k)
        printf("%d",bt->data);          //只输出大于或等于 k 的结点值
    if(bt->lchild!=NULL)
        OutPut(bt->lchild,k);           //递归输出左子树的结点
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
    // 构造二叉排序树：依次插入 45, 24, 53, 12, 37, 93
    //            45
    //          /    \
    //        24      53
    //       /  \       \
    //     12    37      93
    ElemType a[] = {45, 24, 53, 12, 37, 93};
    BiTree T = NULL;
    for (int i = 0; i < 6; i++) T = Insert(T, a[i]);

    KeyType k = 37;
    cout << "二叉排序树中所有不小于 " << k << " 的关键字（从大到小）：";
    OutPut(T, k);                        //教材代码 printf("%d") 连续输出
    cout << endl;
    cout << "（按从大到小依次为 93 53 45 37，故连续输出 93534537）" << endl;

    k = 50;
    cout << "二叉排序树中所有不小于 " << k << " 的关键字（从大到小）：";
    OutPut(T, k);
    cout << endl;
    cout << "（按从大到小依次为 93 53，故连续输出 9353）" << endl;

    k = 100;
    cout << "二叉排序树中所有不小于 " << k << " 的关键字（从大到小）：";
    OutPut(T, k);
    cout << "（无）" << endl;
    return 0;
}

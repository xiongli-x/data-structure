// ============================================================
// 文件：7.3_习题07_BiTree_JudgeAVL.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.4 本节试题精选
//       二、综合应用题 第 07 题；答案见 7.3.5 答案与解析（P303）
// 内容：判断二叉树是否是平衡二叉树 Judge_AVL
// 题目：利用二叉树遍历的思想编写一个判断二叉树是否是平衡二叉树的算法。
// 算法思想：设置二叉树的平衡标记 balance，以标记返回二叉树 bt 是否为平衡
//           二叉树，若为平衡二叉树则返回 1，否则返回 0；h 为二叉树 bt 的高度。
//           采用后序遍历的递归算法：若 bt 为空，高度 0、balance=1；若仅有根结点，
//           高度 1、balance=1；否则递归求左右子树的高度和平衡标记，bt 的高度为
//           最高子树的高度加 1，若左右子树高度差大于 1 则 balance=0；若高度差
//           小于或等于 1 且左右子树都平衡时，balance=1，否则 balance=0。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高（递归工作栈）
// ============================================================
#include <iostream>
#include <cstdlib>
#include <cmath>
using namespace std;

typedef int ElemType;
typedef ElemType KeyType;

typedef struct BSTNode {
    ElemType data;
    struct BSTNode *lchild, *rchild;
} BSTNode, *BiTree;

// 教材代码：判断二叉树 bt 是否是平衡二叉树，balance 为平衡标记，h 为树高
void Judge_AVL(BiTree bt,int &balance,int &h){
    int bl=0,br=0,hl=0,hr=0;            //左右子树的平衡标记和高度
    if(bt==NULL){                       //空树，高度为 0
        h=0;
        balance=1;
    }
    else if(bt->lchild==NULL&&bt->rchild==NULL){ //仅有根结点，则高度为 1
        h=1;
        balance=1;
    }
    else{
        Judge_AVL(bt->lchild,bl,hl);    //递归判断左子树
        Judge_AVL(bt->rchild,br,hr);    //递归判断右子树
        h=(hl>hr?hl:hr)+1;
        if(abs(hl-hr)<2)                //若子树高度差的绝对值<2，则看左右子树是否都平衡
            balance=bl&&br;             //&&为逻辑与，即左右子树都平衡时，二叉树平衡
        else
            balance=0;
    }
}

// 辅助：建立新结点
BSTNode *NewNode(ElemType x) {
    BSTNode *p = (BSTNode *)malloc(sizeof(BSTNode));
    p->data = x;
    p->lchild = p->rchild = NULL;
    return p;
}

int main() {
    // 情形 1：平衡的二叉排序树
    //            45
    //          /    \
    //        24      53
    //       /  \       \
    //     12    37      93
    BiTree T1 = NewNode(45);
    T1->lchild = NewNode(24);
    T1->rchild = NewNode(53);
    T1->lchild->lchild = NewNode(12);
    T1->lchild->rchild = NewNode(37);
    T1->rchild->rchild = NewNode(93);
    int balance, h;
    Judge_AVL(T1, balance, h);
    cout << "情形 1（平衡树）：balance = " << balance << "，h = " << h
         << "（期望 balance=1，h=3）" << endl;

    // 情形 2：单支树 1-2-3-4，不平衡
    BiTree T2 = NewNode(1);
    T2->rchild = NewNode(2);
    T2->rchild->rchild = NewNode(3);
    T2->rchild->rchild->rchild = NewNode(4);
    Judge_AVL(T2, balance, h);
    cout << "情形 2（单支树 1-2-3-4）：balance = " << balance << "，h = " << h
         << "（期望 balance=0，h=4）" << endl;

    // 情形 3：根 6，左子树高度 3、右子树高度 1，高度差为 2，不平衡
    //            6
    //          /   \
    //         2     8
    //        / \
    //       1   4
    //          /
    //         3
    BiTree T3 = NewNode(6);
    T3->lchild = NewNode(2);
    T3->rchild = NewNode(8);
    T3->lchild->lchild = NewNode(1);
    T3->lchild->rchild = NewNode(4);
    T3->lchild->rchild->lchild = NewNode(3);
    Judge_AVL(T3, balance, h);
    cout << "情形 3（根 6 左右子树高度差 2）：balance = " << balance << "，h = " << h
         << "（期望 balance=0，h=4）" << endl;
    return 0;
}

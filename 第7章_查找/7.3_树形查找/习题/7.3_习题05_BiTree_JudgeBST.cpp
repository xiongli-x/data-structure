// ============================================================
// 文件：7.3_习题05_BiTree_JudgeBST.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.4 本节试题精选
//       二、综合应用题 第 05 题；答案见 7.3.5 答案与解析（P302）
// 内容：判断给定的二叉树是否是二叉排序树 JudgeBST
// 题目：试编写一个算法，判断给定的二叉树是否是二叉排序树。
// 算法思想：对给定的二叉树进行中序遍历，若始终能保持前一个值比后一个值小，
//           则说明该二叉树是一棵二叉排序树。用全局变量 predt 保存当前结点
//           中序前驱的值，递归判断左子树、比较前驱与当前结点、再判断右子树。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高（递归工作栈）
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

// 教材代码：判断二叉树 bt 是否是二叉排序树，是返回 1，否则返回 0
KeyType predt=-32767;                   //predt 为全局变量，保存当前结点中序前驱的值，初值为-∞

int JudgeBST(BiTree bt){
    int b1,b2;
    if(bt==NULL)                        //空树
        return 1;
    else{
        b1=JudgeBST(bt->lchild);        //判断左子树是否是二叉排序树
        if(b1==0||predt>=bt->data)      //若左子树返回值为 0 或前驱大于或等于当前结点
            return 0;                   //则不是二叉排序树
        predt=bt->data;                 //保存当前结点的关键字
        b2=JudgeBST(bt->rchild);        //判断右子树
        return b2;                      //返回右子树的结果
    }
}

// 辅助：建立新结点
BSTNode *NewNode(ElemType x) {
    BSTNode *p = (BSTNode *)malloc(sizeof(BSTNode));
    p->data = x;
    p->lchild = p->rchild = NULL;
    return p;
}

// 辅助：按二叉排序树规则插入（用于由关键字序列建树）
BSTNode *Insert(BSTNode *T, ElemType x) {
    if (T == NULL) return NewNode(x);
    if (x < T->data) T->lchild = Insert(T->lchild, x);
    else if (x > T->data) T->rchild = Insert(T->rchild, x);
    return T;
}

int main() {
    // 情形 1：一棵合法的二叉排序树（同习题 01 的树）
    ElemType a[] = {50, 38, 30, 45, 40, 48, 70, 60, 75, 80};
    BiTree T1 = NULL;
    for (int i = 0; i < 10; i++) T1 = Insert(T1, a[i]);
    predt = -32767;                     //每次调用前重置全局前驱
    cout << "情形 1（合法二叉排序树）：JudgeBST = " << JudgeBST(T1) << "（期望 1）" << endl;

    // 情形 2：左孩子 60 大于根 50，违反“左子树 < 根”
    BiTree T2 = NewNode(50);
    T2->lchild = NewNode(60);
    T2->rchild = NewNode(70);
    predt = -32767;
    cout << "情形 2（左子树结点 60 > 根 50）：JudgeBST = " << JudgeBST(T2) << "（期望 0）" << endl;

    // 情形 3：根 50，左 38，右 70，70 的右孩子为 60（60 < 70，违反“右子树 > 根”）
    BiTree T3 = NewNode(50);
    T3->lchild = NewNode(38);
    T3->rchild = NewNode(70);
    T3->rchild->rchild = NewNode(60);
    predt = -32767;
    cout << "情形 3（右子树中 60 < 70）：JudgeBST = " << JudgeBST(T3) << "（期望 0）" << endl;
    return 0;
}

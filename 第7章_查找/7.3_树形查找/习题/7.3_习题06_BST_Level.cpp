// ============================================================
// 文件：7.3_习题06_BST_Level.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.4 本节试题精选
//       二、综合应用题 第 06 题；答案见 7.3.5 答案与解析（P302-P303）
// 内容：求指定结点在给定二叉排序树中的层次 level
// 题目：设计一个算法，求出指定结点在给定二叉排序树中的层次。
// 算法思想：二叉树采用二叉链表存储结构。在二叉排序树中，查找一次就下降一层，
//           因此查找该结点所用的次数就是该结点在二叉排序树中的层次。采用二叉
//           排序树非递归查找算法，用 n 保存查找层次，每查找一次 n 就加 1，
//           直到找到相应的结点。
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

// 教材代码：求指定结点 p 在二叉排序树 bt 中的层次（根结点为第 1 层）
int level(BiTree bt,BSTNode *p){
    int n=0;                            //统计查找次数
    BiTree t=bt;
    if(bt!=NULL){
        n++;
        while(t->data!=p->data){
            if(p->data<t->data)         //在左子树中查找
                t=t->lchild;
            else                        //在右子树中查找
                t=t->rchild;
            n++;                        //层次加 1
        }
    }
    return n;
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

// 辅助：在二叉排序树中查找关键字为 x 的结点，返回其指针
BSTNode *Find(BSTNode *T, ElemType x) {
    while (T != NULL && T->data != x)
        T = (x < T->data) ? T->lchild : T->rchild;
    return T;
}

int main() {
    // 构造二叉排序树：依次插入 45, 24, 53, 12, 37, 93
    ElemType a[] = {45, 24, 53, 12, 37, 93};
    BiTree T = NULL;
    for (int i = 0; i < 6; i++) T = Insert(T, a[i]);

    // 树形：        45
    //             /    \
    //           24      53
    //          /  \       \
    //        12    37      93
    cout << "二叉排序树（45,24,53,12,37,93）：" << endl;
    cout << "          45" << endl;
    cout << "        /    \\" << endl;
    cout << "      24      53" << endl;
    cout << "     /  \\       \\" << endl;
    cout << "   12    37      93" << endl;

    ElemType keys[] = {45, 37, 12, 93};
    for (int i = 0; i < 4; i++) {
        BSTNode *p = Find(T, keys[i]);
        cout << "结点 " << keys[i] << " 在树中的层次为：" << level(T, p) << endl;
    }
    return 0;
}

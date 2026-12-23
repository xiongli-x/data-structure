// ============================================================
// 文件：7.3_习题10_BST_SearchSmall.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.4 本节试题精选
//       二、综合应用题 第 10 题；答案见 7.3.5 答案与解析（P304）
// 内容：在二叉排序树上查找第 k 小的元素 Search_Small
// 题目：编写一个递归算法，在一棵有 n 个结点的、随机建立的二叉排序树上查找
//       第 k（1 <= k <= n）小的元素，并返回指向该结点的指针，要求算法的平均
//       时间复杂度为 O(log2 n)。二叉排序树的每个结点中除 data、lchild、rchild
//       等数据成员外，增加一个 count 成员，保存以该结点为根的子树上的结点个数。
// 算法思想：设 t 为根结点。当 t->lchild 为空时：若 k==1 则 *t 即第 k 小元素；
//           否则第 k 小元素在 *t 的右子树中，递归在右子树中找第 k-1 小元素。
//           当 t->lchild 非空时：若 t->lchild->count==k-1 则 *t 即第 k 小；
//           若 t->lchild->count>k-1，则第 k 小元素在左子树中；
//           若 t->lchild->count<k-1，则在右子树中找第 k-(t->lchild->count+1) 小。
// 时间复杂度：O(h)，平均 O(log2 n)    空间复杂度：O(h)（递归工作栈）
// 注：教材 P304 注释印刷有误，“k 从 11 开始计算”已修正为“k 从 1 开始计算”；
//     P304 正文中的 “k-(t->lchild->count+1)” 按代码原样保留。
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;
typedef ElemType KeyType;

typedef struct BSTNode {
    ElemType data;                      //数据域
    int count;                          //以该结点为根的子树上的结点个数
    struct BSTNode *lchild, *rchild;    //左、右孩子指针
} BSTNode, *BiTree;

// 教材代码：在以 t 为根的子树上寻找第 k 小的元素，返回其所在结点的指针
BSTNode *Search_Small(BSTNode*t,int k){
//在以 t 为根的子树上寻找第 k 小的元素，返回其所在结点的指针。k 从 1 开始计算
//在树结点中增加一个 count 数据成员，存储以该结点为根的子树上的结点个数
    if(k<1||k>t->count) return NULL;
    if(t->lchild==NULL){
        if(k==1) return t;
        else return Search_Small(t->rchild,k-1);
    }
    else{
        if(t->lchild->count==k-1) return t;
        if(t->lchild->count>k-1) return Search_Small(t->lchild,k);
        if(t->lchild->count<k-1)
            return Search_Small(t->rchild, k-(t->lchild->count+1));
    }
}

// 辅助：建立新结点
BSTNode *NewNode(ElemType x) {
    BSTNode *p = (BSTNode *)malloc(sizeof(BSTNode));
    p->data = x;
    p->count = 0;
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

// 辅助：后序遍历统计并填写每个结点的 count（子树结点个数）
int CalcCount(BSTNode *T) {
    if (T == NULL) return 0;
    T->count = CalcCount(T->lchild) + CalcCount(T->rchild) + 1;
    return T->count;
}

int main() {
    // 构造二叉排序树：依次插入 45, 24, 53, 12, 37, 93
    //            45
    //          /    \
    //        24      53
    //       /  \       \
    //     12    37      93
    // 中序序列：12 24 37 45 53 93
    ElemType a[] = {45, 24, 53, 12, 37, 93};
    BiTree T = NULL;
    for (int i = 0; i < 6; i++) T = Insert(T, a[i]);
    CalcCount(T);
    cout << "结点总数 count（根 45）=" << T->count << "，左子树 24 的 count="
         << T->lchild->count << endl;

    cout << "依次查找第 k 小的元素：" << endl;
    for (int k = 1; k <= 6; k++) {
        BSTNode *p = Search_Small(T, k);
        cout << "  第 " << k << " 小：" << (p ? p->data : -1) << endl;
    }

    cout << "越界测试：k = 0 -> " << (Search_Small(T, 0) == NULL ? "NULL" : "非空")
         << "，k = 7 -> " << (Search_Small(T, 7) == NULL ? "NULL" : "非空") << endl;
    return 0;
}

// ============================================================
// 文件：7.3.1_BST_Search.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.1 二叉排序树（P279）
// 内容：二叉排序树的查找（非递归实现）BST_Search
// 说明：从根结点开始，逐层向下比较并选择左/右子树的搜索过程：
//       若相等则查找成功；若小于根结点的关键字，则在左子树上查找；
//       否则在右子树上查找。可用循环实现（也可用递归实现）。
// 时间复杂度：O(h)，h 为树高（最坏 O(n)）    空间复杂度：O(1)
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;
typedef int KeyType;

typedef struct BSTNode {
    ElemType data;                      //数据域
    struct BSTNode *lchild, *rchild;    //左、右孩子指针
} BSTNode, *BiTree;

// 教材代码：二叉排序树的非递归查找
BSTNode *BST_Search(BiTree T,ElemType key){
    while(T!=NULL&&key!=T->data){        //若树空或等于根结点值，则结束循环
        if(key<T->data) T=T->lchild;     //小于，则在左子树上查找
        else T=T->rchild;                //大于，则在右子树上查找
    }
    return T;
}

// 辅助：建立新结点
BSTNode *NewNode(ElemType x) {
    BSTNode *p = (BSTNode *)malloc(sizeof(BSTNode));
    p->data = x;
    p->lchild = p->rchild = NULL;
    return p;
}

// 辅助：中序遍历输出，用于验证二叉排序树的中序序列递增
void InOrder(BiTree T) {
    if (T == NULL) return;
    InOrder(T->lchild);
    cout << T->data << " ";
    InOrder(T->rchild);
}

int main() {
    // 按图 7.4（P279）手工建树：
    //            6
    //          /   \
    //         2     8
    //        / \
    //       1   4
    //          /
    //         3
    BiTree T = NewNode(6);
    T->lchild = NewNode(2);
    T->rchild = NewNode(8);
    T->lchild->lchild = NewNode(1);
    T->lchild->rchild = NewNode(4);
    T->lchild->rchild->lchild = NewNode(3);

    cout << "二叉排序树的中序遍历序列：";
    InOrder(T);
    cout << endl;

    ElemType key = 4;
    BSTNode *p = BST_Search(T, key);
    if (p != NULL)
        cout << "查找 " << key << "：成功，返回结点的关键字为 " << p->data << endl;
    else
        cout << "查找 " << key << "：失败" << endl;

    key = 5;
    p = BST_Search(T, key);
    if (p != NULL)
        cout << "查找 " << key << "：成功，返回结点的关键字为 " << p->data << endl;
    else
        cout << "查找 " << key << "：失败（返回 NULL）" << endl;

    key = 6;
    p = BST_Search(T, key);
    if (p != NULL)
        cout << "查找 " << key << "：成功，返回结点的关键字为 " << p->data << endl;
    else
        cout << "查找 " << key << "：失败" << endl;
    return 0;
}

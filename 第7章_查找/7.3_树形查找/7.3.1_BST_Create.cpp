// ============================================================
// 文件：7.3.1_BST_Create.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.1 二叉排序树（P280）
// 内容：由关键字序列构造二叉排序树 Creat_BST
// 说明：从一棵空树开始，依次将给定元素插入二叉排序树的合适位置
//       （重复关键字的插入被忽略），构造过程调用 BST_Insert。
// 时间复杂度：O(nh)，h 为树高（最坏 O(n^2)）    空间复杂度：O(h)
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

// 教材代码：在二叉排序树 T 中插入关键字为 k 的结点（Creat_BST 调用）
int BST_Insert(BiTree &T,KeyType k){
    if(T==NULL){                        //原树为空，新插入的记录为根结点
        T=(BiTree)malloc(sizeof(BSTNode));
        T->data=k;
        T->lchild=T->rchild=NULL;
        return 1;                       //返回 1，插入成功
    }
    else if(k==T->data)                 //树中存在相同关键字的结点，插入失败
        return 0;
    else if(k<T->data)                  //插入 T 的左子树
        return BST_Insert(T->lchild,k);
    else                                //插入 T 的右子树
        return BST_Insert(T->rchild,k);
}

// 教材代码：依次将 str[] 中 n 个关键字插入二叉排序树 T
void Creat_BST(BiTree &T,KeyType str[],int n){
    T=NULL;                             //初始时 T 为空树
    int i=0;
    while(i<n){                         //依次将每个关键字插入二叉排序树
        BST_Insert(T,str[i]);
        i++;
    }
}

// 辅助：中序遍历输出
void InOrder(BiTree T) {
    if (T == NULL) return;
    InOrder(T->lchild);
    cout << T->data << " ";
    InOrder(T->rchild);
}

// 辅助：求树高
int Height(BiTree T) {
    if (T == NULL) return 0;
    int l = Height(T->lchild), r = Height(T->rchild);
    return (l > r ? l : r) + 1;
}

int main() {
    // 按图 7.6（P280）的构造过程：依次插入 45, 24, 53, 12, 24
    KeyType str[] = {45, 24, 53, 12, 24};
    int n = sizeof(str) / sizeof(str[0]);

    cout << "关键字序列：";
    for (int i = 0; i < n; i++) cout << str[i] << " ";
    cout << endl;

    BiTree T;
    Creat_BST(T, str, n);

    cout << "构造的二叉排序树中序序列：";
    InOrder(T);
    cout << endl;
    cout << "根结点：" << T->data << "，左孩子：" << T->lchild->data
         << "，右孩子：" << T->rchild->data << "，树高：" << Height(T) << endl;
    return 0;
}

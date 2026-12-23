// ============================================================
// 文件：7.3.1_BST_Insert.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.3.1 二叉排序树（P280）
// 内容：二叉排序树的插入 BST_Insert
// 说明：若原二叉排序树为空，则新结点作为根结点直接插入；否则从根结点开始
//       比较，若 k 小于当前结点的关键字则在左子树中递归插入，否则在右子树中
//       递归插入；若树中已存在相同关键字的结点则插入失败（返回 0）。
// 时间复杂度：O(h)，h 为树高（最坏 O(n)）    空间复杂度：O(h)（递归工作栈）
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

// 教材代码：在二叉排序树 T 中插入关键字为 k 的结点（递归实现）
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

// 辅助：中序遍历输出
void InOrder(BiTree T) {
    if (T == NULL) return;
    InOrder(T->lchild);
    cout << T->data << " ";
    InOrder(T->rchild);
}

int main() {
    BiTree T = NULL;                    //初始为空树
    ElemType keys[] = {45, 24, 53, 12, 53};   //最后一个 53 为重复关键字
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        int r = BST_Insert(T, keys[i]);
        cout << "插入 " << keys[i] << "：" << (r ? "成功" : "失败（已存在相同关键字）") << endl;
        cout << "  当前中序序列：";
        InOrder(T);
        cout << endl;
    }

    cout << "最终二叉排序树中序序列：";
    InOrder(T);
    cout << endl;
    return 0;
}

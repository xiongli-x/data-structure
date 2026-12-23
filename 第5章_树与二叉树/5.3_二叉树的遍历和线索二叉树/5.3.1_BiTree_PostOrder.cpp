// ============================================================
// 文件：5.3.1_BiTree_PostOrder.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.1 二叉树的遍历（P141）
// 内容：二叉树的后序遍历（PostOrder，左-右-根）递归算法
// 说明：按照“后序遍历”的访问顺序：递归遍历左子树 → 递归遍历右子树 → 访问根结点。
//       教材调用 visit(T) 时传入的是结点指针，故 visit 定义为接收 BiTree（结点指针）。
//       示例树取教材图 5.9 的二叉树，后序遍历序列为 642531。
// 时间复杂度：O(n)   空间复杂度：O(h)，最坏（单支树）O(n)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;   // 教材用 ElemType 泛指元素类型，这里取 int

typedef struct BiTNode{             //定义二叉树结点类型
    ElemType data;                  //数据域
    struct BiTNode *lchild,*rchild; //分别指向左右孩子的指针
}BiTNode,*BiTree;

// 辅助函数：访问结点（输出结点数据）
void visit(BiTree T){
    cout << T->data << " ";
}

// 教材代码：后序遍历的递归算法
void PostOrder(BiTree T){
    if(T!=NULL){
        PostOrder(T->lchild);       //递归遍历左子树
        PostOrder(T->rchild);       //递归遍历右子树
        visit(T);                   //访问根结点
    }
}

// 辅助函数：新建一个结点
BiTNode *NewNode(ElemType e){
    BiTNode *p = new BiTNode;
    p->data = e;
    p->lchild = NULL;
    p->rchild = NULL;
    return p;
}

int main(){
    // 构造教材图 5.9 的二叉树：
    //         1
    //        / \
    //       2   3
    //        \   \
    //         4   5
    //        /
    //       6
    BiTree T = NewNode(1);
    T->lchild = NewNode(2);
    T->rchild = NewNode(3);
    T->lchild->rchild = NewNode(4);
    T->lchild->rchild->lchild = NewNode(6);
    T->rchild->rchild = NewNode(5);

    cout << "后序遍历序列：";
    PostOrder(T);
    cout << endl;
    cout << "（教材图 5.9 的结果应为 642531）" << endl;

    return 0;
}

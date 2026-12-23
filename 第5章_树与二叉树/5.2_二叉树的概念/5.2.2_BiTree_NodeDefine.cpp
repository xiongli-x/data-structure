// ============================================================
// 文件：5.2.2_BiTree_NodeDefine.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.2.2 二叉树的存储结构（P132）
// 内容：二叉树的链式存储结构 —— 二叉链表结点类型 BiTNode 与二叉链表类型 BiTree 的定义
// 说明：二叉链表结点至少包含 3 个域：左指针域 lchild、数据域 data、右指针域 rchild；
//       BiTree 为指向 BiTNode 的指针类型，通常用来标识一棵二叉树（根指针）。
//       在含有 n 个结点的二叉链表中，共有 n+1 个空链域。
// 时间复杂度：—   空间复杂度：—
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;   // 教材用 ElemType 泛指元素类型，这里取 int

// 教材代码：二叉树的链式存储结构可定义如下
typedef struct BiTNode{             //定义二叉树结点类型
    ElemType data;                  //数据域
    struct BiTNode *lchild,*rchild; //分别指向左右孩子的指针
}BiTNode,*BiTree;

// 辅助函数：新建一个结点
BiTNode *NewNode(ElemType e) {
    BiTNode *p = new BiTNode;
    p->data = e;
    p->lchild = NULL;
    p->rchild = NULL;
    return p;
}

// 辅助函数：先序遍历二叉树并输出
void PreOrderPrint(BiTree T) {
    if (T == NULL) return;
    cout << T->data << " ";
    PreOrderPrint(T->lchild);
    PreOrderPrint(T->rchild);
}

// 辅助函数：统计二叉链表中的空链域个数（空指针算 1 个空链域）
int CountNullPointer(BiTree T) {
    if (T == NULL) return 1;
    return CountNullPointer(T->lchild) + CountNullPointer(T->rchild);
}

int main() {
    // 手工构造一棵二叉树：
    //         1
    //        / \
    //       2   3
    //      / \
    //     4   5
    BiTree T = NewNode(1);
    T->lchild = NewNode(2);
    T->rchild = NewNode(3);
    T->lchild->lchild = NewNode(4);
    T->lchild->rchild = NewNode(5);

    cout << "根结点 T->data = " << T->data << endl;
    cout << "先序遍历序列：";
    PreOrderPrint(T);
    cout << endl;

    // 5 个结点共有 10 个指针域，非空指针 4 个（4 条边），空链域应为 n+1=6 个
    cout << "二叉链表中空链域个数：" << CountNullPointer(T)
         << "（结点数 n=5，验证 n+1=6）" << endl;

    return 0;
}

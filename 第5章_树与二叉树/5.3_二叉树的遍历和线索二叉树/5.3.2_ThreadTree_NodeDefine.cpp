// ============================================================
// 文件：5.3.2_ThreadTree_NodeDefine.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.2 线索二叉树（P144）
// 内容：线索二叉树的存储结构 —— 线索链表结点类型 ThreadNode 与线索二叉树类型 ThreadTree 的定义
// 说明：为区分指针域指向的是孩子还是线索，在结点结构中增设两个标志域 ltag、rtag：
//       ltag=0 表示 lchild 指向左孩子，ltag=1 表示 lchild 指向前驱；
//       rtag=0 表示 rchild 指向右孩子，rtag=1 表示 rchild 指向后继。
//       含 n 个结点的线索二叉树中有 n+1 个空链域，恰好可用于存放前驱/后继线索。
// 时间复杂度：—   空间复杂度：—
// ============================================================
#include <iostream>
using namespace std;

typedef char ElemType;  // 教材线索二叉树示例用字符 A、B、C… 标识结点，这里取 char

// 教材代码：线索二叉树的存储结构可定义为
typedef struct ThreadNode{
    ElemType data;                      //数据元素
    struct ThreadNode *lchild,*rchild;  //左右孩子指针
    int ltag,rtag;                      //左右线索标志
}ThreadNode,*ThreadTree;

// 辅助函数：新建一个未线索化的结点（左右标志初值均为 0）
ThreadNode *NewNode(ElemType e){
    ThreadNode *p = new ThreadNode;
    p->data = e;
    p->lchild = NULL;
    p->rchild = NULL;
    p->ltag = 0;
    p->rtag = 0;
    return p;
}

// 辅助函数：输出结点的数据及两个标志域
void PrintNode(ThreadNode *p){
    cout << "结点 " << p->data << "：ltag=" << p->ltag << "，rtag=" << p->rtag << endl;
}

int main(){
    // 构造教材图 5.17 的二叉树（尚未线索化）：
    //         A
    //        / \
    //       B   C
    //      / \
    //     D   E
    ThreadTree T = NewNode('A');
    T->lchild = NewNode('B');
    T->rchild = NewNode('C');
    T->lchild->lchild = NewNode('D');
    T->lchild->rchild = NewNode('E');

    cout << "线索二叉树结点结构演示（ltag/rtag 初值均为 0，表示指向孩子）：" << endl;
    PrintNode(T);
    PrintNode(T->lchild);
    PrintNode(T->rchild);
    PrintNode(T->lchild->lchild);
    PrintNode(T->lchild->rchild);

    return 0;
}

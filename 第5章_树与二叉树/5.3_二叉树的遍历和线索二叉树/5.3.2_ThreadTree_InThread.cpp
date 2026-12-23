// ============================================================
// 文件：5.3.2_ThreadTree_InThread.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.2 线索二叉树（P144-P145）
// 内容：通过中序遍历对二叉树进行线索化的递归算法 InThread
// 说明：设指针 pre 指向刚刚访问过的结点（即 p 的中序前驱），指针 p 指向当前正在
//       访问的结点。中序遍历过程中：若 p 的左指针为空，则令其指向 pre 并置 ltag=1；
//       若 pre 的右指针为空且 pre 非空，则令其指向 p 并置 rtag=1；然后 pre=p。
//       教材只给出 InThread，建立中序线索二叉树的主过程 CreateInThread 在下一代码框
//       （见 5.3.2_ThreadTree_CreateInThread.cpp），本文件 main 中补做“处理最后一个结点”。
//       示例树取教材图 5.17 的二叉树，中序序列为 DBEAC。
// 时间复杂度：O(n)   空间复杂度：O(h)，最坏（单支树）O(n)
// ============================================================
#include <iostream>
using namespace std;

typedef char ElemType;  // 教材线索二叉树示例用字符 A、B、C… 标识结点，这里取 char

typedef struct ThreadNode{
    ElemType data;                      //数据元素
    struct ThreadNode *lchild,*rchild;  //左右孩子指针
    int ltag,rtag;                      //左右线索标志
}ThreadNode,*ThreadTree;

// 辅助函数：访问结点（输出结点数据）
void visit(ThreadTree p){
    cout << p->data << " ";
}

// 教材代码：通过中序遍历对二叉树线索化的递归算法
void InThread(ThreadTree &p,ThreadTree &pre){
    if(p!=NULL){
        InThread(p->lchild,pre);        //递归，线索化左子树
        if(p->lchild==NULL){            //当前结点的左子树为空
            p->lchild=pre;              //建立当前结点的前驱线索
            p->ltag=1;
        }
        if(pre!=NULL&&pre->rchild==NULL){ //前驱结点非空且其右子树为空
            pre->rchild=p;              //建立前驱结点的后继线索
            pre->rtag=1;
        }
        pre=p;                          //标记当前结点成为刚刚访问过的结点
        InThread(p->rchild,pre);        //递归，线索化右子树
    }
}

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

// 辅助函数：输出线索二叉树中各结点的标志及指针指向（只沿孩子指针下探）
void PrintThreadInfo(ThreadTree p){
    if(p==NULL) return;
    cout << "结点 " << p->data << "：ltag=" << p->ltag << "，lchild=";
    if(p->lchild==NULL)      cout << "NULL";
    else if(p->ltag==1)      cout << "前驱 " << p->lchild->data;
    else                     cout << "左孩子 " << p->lchild->data;
    cout << "；rtag=" << p->rtag << "，rchild=";
    if(p->rchild==NULL)      cout << "NULL";
    else if(p->rtag==1)      cout << "后继 " << p->rchild->data;
    else                     cout << "右孩子 " << p->rchild->data;
    cout << endl;
    if(p->ltag==0) PrintThreadInfo(p->lchild);
    if(p->rtag==0) PrintThreadInfo(p->rchild);
}

int main(){
    // 构造教材图 5.17 的二叉树：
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

    ThreadTree pre = NULL;
    InThread(T,pre);                    //中序线索化
    pre->rchild = NULL;                 //处理遍历的最后一个结点（与 CreateInThread 一致）
    pre->rtag = 1;

    cout << "中序线索化后（中序序列 DBEAC）：" << endl;
    PrintThreadInfo(T);
    cout << "最后一个结点 " << pre->data << " 的 rchild 置空，rtag=1" << endl;

    return 0;
}

// ============================================================
// 文件：5.3.2_ThreadTree_Nextnode.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.2 线索二叉树（P145）
// 内容：在中序线索二叉树中求结点 p 的中序后继 Nextnode
// 说明：若 p->rtag==1，则 rchild 直接指向其后继（线索），返回 p->rchild；
//       若 p->rtag==0，则其后继为右子树中最左下结点（右子树的中序第一个结点），
//       即调用 Firstnode(p->rchild) 求得。
//       示例树取教材图 5.17 的二叉树，中序序列为 DBEAC。
// 时间复杂度：O(h)   空间复杂度：O(1)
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

// 教材代码：建立中序线索二叉树的主过程
void CreateInThread(ThreadTree T){
    ThreadTree pre=NULL;
    if(T!=NULL){                        //非空二叉树，线索化
        InThread(T,pre);                //线索化二叉树
        pre->rchild=NULL;               //处理遍历的最后一个结点
        pre->rtag=1;
    }
}

// 教材代码：求中序序列中的第一个结点
ThreadNode *Firstnode(ThreadNode *p){
    while(p->ltag==0) p=p->lchild;      //沿左孩子链走到最左下结点
    return p;
}

// 教材代码：求结点 p 在中序序列中的后继
ThreadNode *Nextnode(ThreadNode *p){
    if(p->rtag==0) return Firstnode(p->rchild); //右子树中最左下结点
    else return p->rchild;                      //若 rtag==1 则直接返回后继线索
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

    CreateInThread(T);                  //建立中序线索二叉树

    cout << "各结点在中序序列中的后继：" << endl;
    for(ThreadNode *p = Firstnode(T); p != NULL; p = Nextnode(p)){
        ThreadNode *q = Nextnode(p);
        cout << p->data << " 的后继为 ";
        if(q != NULL) cout << q->data;
        else          cout << "NULL";
        cout << endl;
    }
    cout << "（中序序列应为 DBEAC）" << endl;

    return 0;
}

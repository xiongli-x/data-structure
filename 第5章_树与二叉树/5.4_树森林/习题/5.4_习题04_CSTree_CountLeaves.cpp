// ============================================================
// 文件：5.4_习题04_CSTree_CountLeaves.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.4.4 本节试题精选
//       二、综合应用题 第 04 题；答案见 5.4.5 答案与解析（P180）
// 题目：编程求以孩子兄弟表示法存储的森林的叶子结点数。
// 算法思想：当森林（树）以孩子兄弟表示法存储时，若结点没有孩子（fch==NULL），
//           则它必是叶子，总的叶结点数是孩子子树（fch）上的叶子数和兄弟子树（nsib）
//           上的叶子结点数之和。
// 时间复杂度：O(n)    空间复杂度：O(h)（递归栈深度，h 为树高/链表深度）
// ============================================================
#include <iostream>
using namespace std;

typedef char ElemType;

// ---------- 教材代码（P180） ----------
typedef struct node
{
    ElemType data;              //数据域
    struct node *fch,*nsib;     //孩子与兄弟域
}*Tree;
int Leaves(Tree t){             //计算以孩子兄弟表示法存储的森林的叶子数
    if(t==NULL)
        return 0;               //树空返回 0
    if(t->fch==NULL)            //若结点无孩子，则该结点必是叶子
        return 1+Leaves(t->nsib);   //返回叶结点和其兄弟子树中的叶结点数
    else                        //孩子子树和兄弟子树中叶子数之和
        return Leaves(t->fch)+Leaves(t->nsib);
}

// ---------- 辅助函数 ----------
node *NewNode(ElemType e) {
    node *p = new node;
    p->data = e;
    p->fch = NULL;
    p->nsib = NULL;
    return p;
}

int main() {
    // 构造森林（两棵树，根结点互为兄弟）：
    // 第 1 棵：A 的孩子为 B、C、D；B 的孩子为 E、F；C 的孩子为 G
    //          叶子为 D、E、F、G，共 4 个
    // 第 2 棵：H 的孩子为 I、J；叶子为 I、J，共 2 个
    node *A = NewNode('A');
    node *B = NewNode('B');
    node *C = NewNode('C');
    node *D = NewNode('D');
    node *E = NewNode('E');
    node *F = NewNode('F');
    node *G = NewNode('G');
    node *H = NewNode('H');
    node *I = NewNode('I');
    node *J = NewNode('J');

    // 兄弟关系
    B->nsib = C;
    C->nsib = D;
    E->nsib = F;
    I->nsib = J;
    A->nsib = H;                // 森林中第二棵树的根 H 视为 A 的兄弟
    // 孩子关系
    A->fch = B;
    B->fch = E;
    C->fch = G;
    H->fch = I;

    cout << "森林中第 1 棵树：A(B(E,F), C(G), D)" << endl;
    cout << "森林中第 2 棵树：H(I, J)" << endl;
    cout << "森林的叶子结点总数 Leaves(A) = " << Leaves(A)
         << "（应为 4 + 2 = 6）" << endl;
    return 0;
}

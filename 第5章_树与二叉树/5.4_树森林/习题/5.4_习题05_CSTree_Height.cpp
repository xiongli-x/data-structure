// ============================================================
// 文件：5.4_习题05_CSTree_Height.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.4.4 本节试题精选
//       二、综合应用题 第 05 题；答案见 5.4.5 答案与解析（P180）
// 题目：以孩子兄弟链表为存储结构，请设计递归算法求树的深度。
// 算法思想：采用递归算法，若树为空，高度为零；否则，高度为第一个孩子树高度加 1
//           和兄弟子树高度的大者。其非递归算法使用队列，逐层遍历树，取得树的高度。
// 时间复杂度：O(n)    空间复杂度：O(h)（递归栈深度）
// ============================================================
#include <iostream>
using namespace std;

typedef char ElemType;

// ---------- 教材代码（P180） ----------
typedef struct CSNode{
    ElemType data;
    struct CSNode *firstchild,*nextsibling;
}CSNode,*CSTree;

int Height(CSTree bt){
    //递归求以孩子兄弟链表表示的树的深度
    int hc,hs;
    if(bt==NULL)
        return 0;
    else{//否则，高度取孩子高度+1和兄弟子树高度的大者
        hc=Height(bt->firstchild);      //第一个孩子树高
        hs=Height(bt->nextsibling);     //兄弟树高
        if(hc+1>hs)
            return hc+1;
        else
            return hs;
    }
}

// ---------- 辅助函数 ----------
CSNode *NewNode(ElemType e) {
    CSNode *p = new CSNode;
    p->data = e;
    p->firstchild = NULL;
    p->nextsibling = NULL;
    return p;
}

int main() {
    // 树：A 的孩子为 B、C、D；B 的孩子为 E、F；C 的孩子为 G
    // 最深的路径为 A-B-E（或 A-C-G），深度为 3
    CSTree A = NewNode('A');
    CSNode *B = NewNode('B');
    CSNode *C = NewNode('C');
    CSNode *D = NewNode('D');
    CSNode *E = NewNode('E');
    CSNode *F = NewNode('F');
    CSNode *G = NewNode('G');

    A->firstchild = B;
    B->nextsibling = C;
    C->nextsibling = D;
    B->firstchild = E;
    E->nextsibling = F;
    C->firstchild = G;

    cout << "树：A(B(E,F), C(G), D)" << endl;
    cout << "树的深度 Height(A) = " << Height(A) << "（应为 3）" << endl;
    cout << "空树深度 Height(NULL) = " << Height(NULL) << "（应为 0）" << endl;
    cout << "单结点树深度 Height(C) = " << Height(C) << "（C 带子树 G，应为 2）" << endl;
    cout << "叶结点树深度 Height(D) = " << Height(D) << "（应为 1）" << endl;
    return 0;
}

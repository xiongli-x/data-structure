// ============================================================
// 文件：5.4.1_Tree_FirstChildNextSibling.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.4.1 树的存储结构（P169-P170）
//       （3. 孩子兄弟表示法，代码框在 P170）
// 内容：树的孩子兄弟表示法（二叉树表示法）存储结构定义（CSNode、CSTree）
// 说明：孩子兄弟表示法采用二叉链表作为树的存储结构。每个结点包含三部分：
//       数据域 data、指向第一个孩子的指针 firstchild、指向下一个兄弟的指针 nextsibling。
//       这种结构以“左孩子—右兄弟”的方式，将树映射为二叉树形式。
// 时间复杂度：查找第一个孩子 O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef char ElemType;

// ---------- 教材代码：孩子兄弟表示法的存储结构描述（P170） ----------
typedef struct CSNode{
    ElemType data;                              //数据域
    struct CSNode *firstchild,*nextsibling;     //第一个孩子和右兄弟指针
}CSNode,*CSTree;

// 辅助函数：创建一个新结点（孩子、兄弟指针均为空）
CSNode *NewNode(ElemType e) {
    CSNode *p = new CSNode;
    p->data = e;
    p->firstchild = NULL;
    p->nextsibling = NULL;
    return p;
}

// 辅助函数：按“先根遍历”输出以 t 为第一棵树的子树森林（对应二叉树的先序遍历）
void PreRootOrder(CSTree t) {
    if (t == NULL) return;
    cout << t->data << " ";
    PreRootOrder(t->firstchild);
    PreRootOrder(t->nextsibling);
}

int main() {
    // 按图 5.22 的树构造孩子兄弟链表：
    // A 的孩子依次为 B、C、D；B 的孩子依次为 E、F；C 的孩子为 G
    CSTree A = NewNode('A');
    CSNode *B = NewNode('B');
    CSNode *C = NewNode('C');
    CSNode *D = NewNode('D');
    CSNode *E = NewNode('E');
    CSNode *F = NewNode('F');
    CSNode *G = NewNode('G');

    A->firstchild = B;              // A 的第一个孩子是 B
    B->nextsibling = C;             // B 的下一个兄弟是 C
    C->nextsibling = D;             // C 的下一个兄弟是 D
    B->firstchild = E;              // B 的第一个孩子是 E
    E->nextsibling = F;             // E 的下一个兄弟是 F
    C->firstchild = G;              // C 的第一个孩子是 G

    cout << "按孩子兄弟表示法构造的树（图 5.22）：" << endl;
    cout << "先根遍历序列：";
    PreRootOrder(A);
    cout << endl;

    cout << "各结点的第一个孩子与下一个兄弟：" << endl;
    CSNode *nodes[] = {A, B, C, D, E, F, G};
    for (int i = 0; i < 7; i++) {
        cout << "结点 " << nodes[i]->data << "：firstchild = "
             << (nodes[i]->firstchild ? nodes[i]->firstchild->data : '#')
             << "，nextsibling = "
             << (nodes[i]->nextsibling ? nodes[i]->nextsibling->data : '#') << endl;
    }
    return 0;
}

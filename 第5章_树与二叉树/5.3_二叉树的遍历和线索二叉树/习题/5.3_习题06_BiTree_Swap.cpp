// ============================================================
// 文件：5.3_习题06_BiTree_Swap.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 06 题；答案见 5.3.4 答案与解析（P160）
// 题目：设树 B 是一棵采用链式结构存储的二叉树，写一个把树 B 中所有结点的左右子树
//       进行交换的函数。
// 算法思想：采用递归算法，首先交换 b 结点的左孩子的左右子树，然后交换 b 结点的
//           右孩子的左右子树，最后交换 b 结点的左右孩子，当结点为空时递归结束
//           （后序遍历的思想）。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高（递归栈）
// ============================================================
#include <cstdlib>
#include <iostream>
using namespace std;

typedef char ElemType;

typedef struct BiTNode {
    ElemType data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

// 教材代码：本算法递归地交换二叉树的左右子树
void swap(BiTree b) {
    if (b) {
        swap(b->lchild);                    // 递归地交换左子树
        swap(b->rchild);                    // 递归地交换右子树
        BiTNode *temp = b->lchild;          // 交换左右孩子结点
        b->lchild = b->rchild;
        b->rchild = temp;
    }
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
BiTree BuildTree(const char *s, int &i) {
    char c = s[i++];
    if (c == '#' || c == '\0')
        return NULL;
    BiTree p = (BiTree)malloc(sizeof(BiTNode));
    p->data = c;
    p->lchild = BuildTree(s, i);
    p->rchild = BuildTree(s, i);
    return p;
}
BiTree BuildTree(const char *s) {
    int i = 0;
    return BuildTree(s, i);
}
// 先序输出
void PreOrder(BiTree T) {
    if (T) {
        cout << T->data << " ";
        PreOrder(T->lchild);
        PreOrder(T->rchild);
    }
}
// 中序输出
void InOrder(BiTree T) {
    if (T) {
        InOrder(T->lchild);
        cout << T->data << " ";
        InOrder(T->rchild);
    }
}

int main() {
    // 二叉树：        A
    //               /   \
    //              B     C
    //             / \   / \
    //            D   E F   G
    // 先序 ABD##E##CF##G##；交换后应为 A(C(G,F), B(E,D))
    BiTree T = BuildTree("ABD##E##CF##G##");
    cout << "交换前 先序："; PreOrder(T); cout << endl;
    cout << "交换前 中序："; InOrder(T);  cout << endl;

    swap(T);

    cout << "交换后 先序："; PreOrder(T); cout << "（期望 A C G F B E D）" << endl;
    cout << "交换后 中序："; InOrder(T);  cout << "（期望 G C F A E B D）" << endl;

    // 只有左孩子的树 A(B, #)，交换后只有右孩子 A(#, B)
    BiTree T2 = BuildTree("AB###");
    cout << "原树 A(B,#) 先序："; PreOrder(T2); cout << endl;
    swap(T2);
    cout << "交换后 先序："; PreOrder(T2) ; cout << "（期望 A B，且 B 变为右孩子）" << endl;
    cout << "交换后 中序："; InOrder(T2) ; cout << "（期望 A B）" << endl;
    return 0;
}

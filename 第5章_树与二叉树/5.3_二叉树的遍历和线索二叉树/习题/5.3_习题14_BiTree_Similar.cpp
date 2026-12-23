// ============================================================
// 文件：5.3_习题14_BiTree_Similar.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 14 题；答案见 5.3.4 答案与解析（P165）
// 题目：试设计判断两棵二叉树是否相似的算法。所谓二叉树 T1 和 T2 相似，指的是 T1 和
//       T2 都是空的二叉树或都只有一个根结点；或者 T1 的左子树和 T2 的左子树是相似的，
//       且 T1 的右子树和 T2 的右子树是相似的。
// 算法思想：采用递归的思想求解。若 T1 和 T2 都是空树，则相似；若有一个为空另一个
//           不空，则必然不相似；否则递归地比较它们的左右子树是否相似：
//           f(T1,T2)=1（T1==T2==NULL）；f(T1,T2)=0（T1、T2 之一为 NULL）；
//           f(T1,T2)=f(T1->lchild,T2->lchild)&&f(T1->rchild,T2->rchild)（均不空）。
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

// 教材代码：采用递归的算法判断两棵二叉树是否相似
int similar(BiTree T1, BiTree T2) {
    int leftS, rightS;
    if (T1 == NULL && T2 == NULL)           // 两棵树皆空
        return 1;
    else if (T1 == NULL || T2 == NULL)      // 只有一棵树为空
        return 0;
    else {                                  // 递归判断
        leftS = similar(T1->lchild, T2->lchild);
        rightS = similar(T1->rchild, T2->rchild);
        return leftS && rightS;
    }
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
BiTree BuildTree(const char *str, int &idx) {
    char c = str[idx++];
    if (c == '#' || c == '\0')
        return NULL;
    BiTree p = (BiTree)malloc(sizeof(BiTNode));
    p->data = c;
    p->lchild = BuildTree(str, idx);
    p->rchild = BuildTree(str, idx);
    return p;
}
BiTree BuildTree(const char *str) {
    int idx = 0;
    return BuildTree(str, idx);
}

int main() {
    // T1: A(B(D,E), C(F,G))，先序 ABD##E##CF##G##
    BiTree T1 = BuildTree("ABD##E##CF##G##");
    // T2: 与 T1 形状完全相同但值不同，先序 XYZ##W##UV##Q##
    BiTree T2 = BuildTree("XYZ##W##UV##Q##");
    // T3: A(B(D,E), C(F,#))，先序 ABD##E##CF###，形状与 T1 不同
    BiTree T3 = BuildTree("ABD##E##CF###");
    // T4: A(B(D,#), C(#,G))，先序 ABD###C#G##
    BiTree T4 = BuildTree("ABD###C#G##");

    cout << "T1 = A(B(D,E),C(F,G))，T2 = X(Y(Z,W),U(V,Q))" << endl;
    cout << "similar(T1,T2) = " << similar(T1, T2) << "（形状相同，期望 1）" << endl;
    cout << "similar(T1,T1) = " << similar(T1, T1) << "（期望 1）" << endl;
    cout << "T3 = A(B(D,E),C(F,#))" << endl;
    cout << "similar(T1,T3) = " << similar(T1, T3) << "（形状不同，期望 0）" << endl;
    cout << "T4 = A(B(D,#),C(#,G))" << endl;
    cout << "similar(T1,T4) = " << similar(T1, T4) << "（左右孩子分布不同，期望 0）" << endl;
    cout << "similar(NULL,NULL) = " << similar(NULL, NULL) << "（两棵空树，期望 1）" << endl;
    cout << "similar(T1,NULL) = " << similar(T1, NULL) << "（一棵空一棵不空，期望 0）" << endl;
    return 0;
}

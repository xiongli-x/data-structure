// ============================================================
// 文件：5.3_习题05_BiTree_DSonNodes.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 05 题；答案见 5.3.4 答案与解析（P160）
// 题目：假设二叉树采用二叉链表存储结构存储，试设计一个算法，计算一棵给定二叉树的
//       所有双分支结点数。
// 算法思想：递归模型：b 为空时 f(b)=0；b 为双分支结点（左右孩子均不空）时
//           f(b)=f(b->lchild)+f(b->rchild)+1；其他情况（单分支或叶结点）时
//           f(b)=f(b->lchild)+f(b->rchild)。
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

// 教材代码：计算二叉树 b 中所有双分支结点数
int DSonNodes(BiTree b) {
    if (b == NULL)
        return 0;
    else if (b->lchild != NULL && b->rchild != NULL)    // 双分支结点
        return DSonNodes(b->lchild) + DSonNodes(b->rchild) + 1;
    else                                                // 单分支结点或叶结点
        return DSonNodes(b->lchild) + DSonNodes(b->rchild);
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

int main() {
    // 满二叉树：A(B(D,E), C(F,G))，先序 ABD##E##CF##G##
    // 双分支结点：A、B、C，共 3 个
    BiTree T1 = BuildTree("ABD##E##CF##G##");
    cout << "满二叉树 A(B(D,E),C(F,G))：DSonNodes = " << DSonNodes(T1) << "（期望 3）" << endl;

    // A(B(D,E), C(F,#))，先序 ABD##E##CF###
    // 双分支结点：A、B，共 2 个（C 只有左孩子，不是双分支）
    BiTree T2 = BuildTree("ABD##E##CF###");
    cout << "二叉树 A(B(D,E),C(F,#))：DSonNodes = " << DSonNodes(T2) << "（期望 2）" << endl;

    // 单支树 A-B-C，先序 ABCD####（均为单分支结点），双分支数 0
    BiTree T3 = BuildTree("ABCD####");
    cout << "单支树 A-B-C-D：DSonNodes = " << DSonNodes(T3) << "（期望 0）" << endl;

    // 空树
    cout << "空树：DSonNodes = " << DSonNodes(NULL) << "（期望 0）" << endl;
    return 0;
}

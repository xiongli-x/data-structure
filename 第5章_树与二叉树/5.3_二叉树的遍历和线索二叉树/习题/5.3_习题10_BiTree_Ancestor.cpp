// ============================================================
// 文件：5.3_习题10_BiTree_Ancestor.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 10 题；答案见 5.3.4 答案与解析（P162-P163）
// 题目：设一棵二叉树的结点结构为 (LLINK, INFO, RLINK)，ROOT 为指向该二叉树根结点的
//       指针，p 和 q 分别为指向该二叉树中任意两个结点的指针，试编写算法 ANCESTOR
//       (ROOT, p, q, r)，找到 p 和 q 的最近公共祖先结点 r。
// 算法思想：采用后序非递归算法，栈中存放二叉树结点的指针，当访问到某结点时，栈中
//           所有元素均为该结点的祖先。后序遍历必然先遍历到结点 p，栈中元素均为 p 的
//           祖先，先将栈复制到另一辅助栈中；继续遍历到结点 q 时，将栈中元素从栈顶
//           开始逐个到辅助栈中去匹配，第一个匹配（相等）的元素就是 p 和 q 的最近
//           公共祖先。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高
// 注：教材中栈数组 s[]、s1[] 未给容量，top=0;bt=ROOT; 缺少类型声明，i、j、top1 未声明，
//     本文件补齐为 `stack s[MaxSize], s1[MaxSize];`、`int top=0; BiTree bt=ROOT;` 及
//     `int i, j, top1=0;`，算法未变。
// ============================================================
#include <cstdlib>
#include <iostream>
using namespace std;

typedef char ElemType;

typedef struct BiTNode {
    ElemType data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

#define MaxSize 100

typedef struct {
    BiTree t;
    int tag;                                // tag=0 表示左孩子已被访问，tag=1 表示右孩子已被访问
} stack;

stack s[MaxSize], s1[MaxSize];              // 栈，容量足够大

// 教材代码：本算法求二叉树中 p 和 q 指向结点的最近公共结点
BiTree Ancestor(BiTree ROOT, BiTNode *p, BiTNode *q) {
    int top = 0;
    BiTree bt = ROOT;
    int i, j, top1 = 0;
    while (bt != NULL || top > 0) {
        while (bt != NULL) {
            s[++top].t = bt;
            s[top].tag = 0;
            bt = bt->lchild;                // 沿左分支向下
        }
        while (top != 0 && s[top].tag == 1) {
            // 假定 p 在 q 的左侧，遇到 p 时，栈中元素均为 p 的祖先
            if (s[top].t == p) {
                for (i = 1; i <= top; i++)
                    s1[i] = s[i];           // 将栈 s 的元素转入辅助栈 s1 保存
                top1 = top;
            }
            if (s[top].t == q)              // 找到 q 结点
                for (i = top; i > 0; i--) { // 将栈中元素的树结点到 s1 中去匹配
                    for (j = top1; j > 0; j--)
                        if (s1[j].t == s[i].t)
                            return s[i].t;  // p 和 q 的最近公共祖先已找到
                }
            top--;                          // 退栈
        } // while
        if (top != 0) {
            s[top].tag = 1;
            bt = s[top].t->rchild;          // 沿右分支向下遍历
        }
    } // while
    return NULL;                            // p 和 q 无公共祖先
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
// 按结点值查找结点指针
BiTNode *FindNode(BiTree T, ElemType x) {
    if (T == NULL)
        return NULL;
    if (T->data == x)
        return T;
    BiTNode *p = FindNode(T->lchild, x);
    if (p != NULL)
        return p;
    return FindNode(T->rchild, x);
}
void Test(BiTree T, char pv, char qv) {
    BiTNode *p = FindNode(T, pv);
    BiTNode *q = FindNode(T, qv);
    BiTNode *r = Ancestor(T, p, q);
    cout << "p=" << pv << "(" << (p ? "存在" : "NULL") << ")"
         << "  q=" << qv << "(" << (q ? "存在" : "NULL") << ")"
         << "  -> 最近公共祖先 r = " << (r ? r->data : '#') << endl;
}

int main() {
    // 满二叉树：        A
    //                 /   \
    //                B     C
    //               / \   / \
    //              D   E F   G
    // 先序 ABD##E##CF##G##；后序 D E B F G C A
    BiTree T = BuildTree("ABD##E##CF##G##");
    cout << "二叉树 A(B(D,E),C(F,G))，后序序列：D E B F G C A" << endl;

    Test(T, 'D', 'E');                      // 期望 B
    Test(T, 'D', 'F');                      // 期望 A
    Test(T, 'B', 'C');                      // 期望 A
    Test(T, 'F', 'G');                      // 期望 C
    Test(T, 'E', 'F');                      // 期望 A

    // 单支树 A-B-C-D（每个结点只有左孩子），先序 ABCD####；后序 D C B A
    BiTree T2 = BuildTree("ABCD####");
    cout << "单支树 A-B-C-D（后序 D C B A）：" << endl;
    Test(T2, 'D', 'B');                     // p=D 在 q=B 左侧，期望 B
    Test(T2, 'C', 'A');                     // p=C 在 q=A 左侧，期望 A
    // 注意：算法假定 p 在 q 左侧（后序遍历中 p 先于 q 访问）；p='B'、q='D' 时
    // q 先于 p 被访问，不满足假定，结果返回 NULL（#），验证如下：
    Test(T2, 'B', 'D');                     // 期望 #（不满足 p 在 q 左侧的假定）
    return 0;
}

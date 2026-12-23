// ============================================================
// 文件：5.3_习题09_BiTree_SearchAncestors.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 09 题；答案见 5.3.4 答案与解析（P161-P162）
// 题目：在二叉树中查找值为 x 的结点，试编写算法（用 C 语言）打印值为 x 的结点的
//       所有祖先，假设值为 x 的结点不多于一个。
// 算法思想：采用非递归后序遍历，最后访问根结点。访问到值为 x 的结点时，栈中所有
//           元素均为该结点的祖先，依次出栈打印即可。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高
// 注：教材中栈数组 s[] 未给容量、top 未声明，这里补为 `stack s[MaxSize];` 与
//     `int top = 0; int i;`；教材找到 x 后用 exit(1) 结束程序，为便于演示改为 return。
//     教材打印用 "%d" 输出 char 型 data，会打印其 ASCII 码，此处保留教材原样。
// ============================================================
#include <cstdio>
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
    int tag;
} stack;                                    // tag=0 表示左孩子被访问，tag=1 表示右孩子被访问

// 教材代码：在二叉树 bt 中，查找值为 x 的结点，并打印其所有祖先
void Search(BiTree bt, ElemType x) {
    stack s[MaxSize];                       // 栈容量足够大
    int top = 0;
    int i;
    while (bt != NULL || top > 0) {
        while (bt != NULL && bt->data != x) {   // 结点入栈
            s[++top].t = bt;
            s[top].tag = 0;
            bt = bt->lchild;                // 沿左分支向下
        }
        if (bt != NULL && bt->data == x) {  // 找到 x
            printf("所查结点的所有祖先结点的值为：\n");
            for (i = 1; i <= top; i++)
                printf("%d", s[i].t->data); // 输出祖先值后结束
            printf("\n");
            return;                         // 教材为 exit(1)，此处改为 return 便于演示
        }
        while (top != 0 && s[top].tag == 1) // 退栈（空遍历）
            top--;
        if (top != 0) {
            s[top].tag = 1;
            bt = s[top].t->rchild;          // 沿右分支向下遍历
        }
    } // while(bt!=NULL||top>0)
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
BiTree BuildTree(const char *s, int &idx) {
    char c = s[idx++];
    if (c == '#' || c == '\0')
        return NULL;
    BiTree p = (BiTree)malloc(sizeof(BiTNode));
    p->data = c;
    p->lchild = BuildTree(s, idx);
    p->rchild = BuildTree(s, idx);
    return p;
}
BiTree BuildTree(const char *s) {
    int idx = 0;
    return BuildTree(s, idx);
}

int main() {
    // 满二叉树：        A
    //                 /   \
    //                B     C
    //               / \   / \
    //              D   E F   G
    // 先序：ABD##E##CF##G##
    BiTree T = BuildTree("ABD##E##CF##G##");

    cout << "在二叉树 A(B(D,E),C(F,G)) 中查找：" << endl;

    cout << "[查找 E] ";
    Search(T, 'E');                         // 祖先为 A、B（'A'=65, 'B'=66）
    cout << "        （说明：教材用 %d 打印，65 66 即字符 A B 的 ASCII 码）" << endl;

    cout << "[查找 G] ";
    Search(T, 'G');                         // 祖先为 A、C（65 67）
    cout << "        （期望 65 67，即 A C）" << endl;

    cout << "[查找 C] ";
    Search(T, 'C');                         // 祖先为 A（65）
    cout << "        （期望 65，即 A）" << endl;

    cout << "[查找 A] ";                    // 根结点没有祖先，只打印提示
    Search(T, 'A');
    cout << "        （根结点无祖先，无值输出）" << endl;

    cout << "[查找不存在的 Z] ";
    Search(T, 'Z');
    cout << "        （未找到，无输出）" << endl;
    return 0;
}

// ============================================================
// 文件：5.3_习题16_BTree_BtreeToExp.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 16 题（2017 统考真题）；答案见 5.3.4 答案与解析（P166-P167）
// 题目：请设计一个算法，将给定的表达式树（二叉树）转换为等价的中缀表达式（通过
//       括号反映操作符的计算次序）并输出。例如，当下列两棵表达式树作为算法的输入时：
//       树1：根 *，左 +（a,b），右 *（c, -（# , d））；
//       树2：根 +，左 *（a,b），右 -（# , -（c,d））；
//       输出的等价中缀表达式分别为 (a+b)*(c*(-d)) 和 (a*b)+(-(c-d))。
//       二叉树结点定义：typedef struct node{ char data[10]; struct node *left,*right; }BTree;
// 算法思想：表达式树的中序序列加上必要的括号即等价的中缀表达式，可基于二叉树的中序
//           遍历策略得到。表达式最外层（对应根结点）和操作数（对应叶结点）不需要添加
//           括号。除根结点和叶结点外，遍历到其他结点时在遍历其左子树之前加上左括号，
//           遍历完右子树后加上右括号。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高（递归栈）
// ============================================================
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace std;

// 二叉树结点定义（教材原样）
typedef struct node {
    char data[10];                          // 存储操作数或操作符
    struct node *left, *right;
} BTree;

void BtreeToExp(BTree *root, int deep);     // 前置声明（教材中 BtreeToE 定义在 BtreeToExp 之前）

// 教材代码：将表达式树转换为等价中缀表达式并输出
void BtreeToE(BTree *root) {
    BtreeToExp(root, 1);                    // 根的高度为 1
}
void BtreeToExp(BTree *root, int deep) {
    if (root == NULL) return;               // 空结点返回
    else if (root->left == NULL && root->right == NULL) // 若为叶结点
        printf("%s", root->data);           // 输出操作数，不加括号
    else {
        if (deep > 1) printf("(");          // 若有子表达式则加一层括号
        BtreeToExp(root->left, deep + 1);
        printf("%s", root->data);           // 输出操作符
        BtreeToExp(root->right, deep + 1);
        if (deep > 1) printf(")");          // 若有子表达式则加一层括号
    }
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
BTree *NewNode(const char *s, BTree *left, BTree *right) {
    BTree *p = (BTree *)malloc(sizeof(BTree));
    strcpy(p->data, s);
    p->left = left;
    p->right = right;
    return p;
}
BTree *Leaf(const char *s) {
    return NewNode(s, NULL, NULL);
}

int main() {
    // 树 1：(a+b)*(c*(-d))
    //          *
    //        /   \
    //       +     *
    //      / \   / \
    //     a   b c   -
    //                \
    //                 d
    BTree *T1 = NewNode("*",
                        NewNode("+", Leaf("a"), Leaf("b")),
                        NewNode("*", Leaf("c"), NewNode("-", NULL, Leaf("d"))));
    printf("表达式树1 输出的中缀表达式：");
    BtreeToE(T1);
    printf("\n（期望 (a+b)*(c*(-d))）\n");

    // 树 2：(a*b)+(-(c-d))
    //          +
    //        /   \
    //       *     -
    //      / \     \
    //     a   b     -
    //              / \
    //             c   d
    BTree *T2 = NewNode("+",
                        NewNode("*", Leaf("a"), Leaf("b")),
                        NewNode("-", NULL,
                                NewNode("-", Leaf("c"), Leaf("d"))));
    printf("表达式树2 输出的中缀表达式：");
    BtreeToE(T2);
    printf("\n（期望 (a*b)+(-(c-d))）\n");

    // 只有单个操作数的表达式树：a
    BTree *T3 = Leaf("x");
    printf("单个操作数表达式树：");
    BtreeToE(T3);
    printf("\n（期望 x）\n");
    return 0;
}

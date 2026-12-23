// ============================================================
// 文件：5.3_习题15_BTree_WPL.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 15 题（2014 统考真题）；答案见 5.3.4 答案与解析（P165-P166）
// 题目：二叉树的带权路径长度（WPL）是二叉树中所有叶结点的带权路径长度之和。给定
//       一棵二叉树 T，采用二叉链表存储，结点结构为 left | weight | right，其中叶结点
//       的 weight 域保存该结点的非负权值。设 root 为指向 T 的根结点的指针，请设计
//       求 T 的 WPL 的算法。要求：1) 给出算法的基本设计思想；2) 使用 C 或 C++ 给出
//       二叉树结点的数据类型定义；3) 根据设计思想描述算法，关键之处给出注释。
// 算法思想（方法1）：叶结点的带权路径长度 = 该结点的 weight 域的值 × 该结点的深度。
//           设根结点深度为 0，若某结点深度为 d，则其孩子深度为 d+1。递归遍历二叉树，
//           若遍历到叶结点，则返回该结点的带权路径长度，否则返回其左右子树的带权
//           路径长度之和。即 WPL1(root,d)：叶结点返回 weight*d，否则返回
//           WPL1(root->left,d+1)+WPL1(root->right,d+1)。
// 算法思想（方法2）：若借用非叶结点的 weight 域保存其孩子结点中 weight 域值的和，
//           则树的 WPL 等于树中所有非叶结点 weight 域值之和。采用后序遍历策略，递归
//           计算每个非叶结点的 weight 域的值，则树 T 的 WPL 等于根结点左子树的 WPL
//           加上右子树的 WPL 再加上根结点中 weight 域的值；遍历到叶结点时 return 0。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高（递归栈）
// 注：教材中两种解法都把函数命名为 WPL（且方法1 的 WPL 调用了后定义的 WPL1），
//     同一文件无法重名，故方法2 的函数记为 WPL2；并为 WPL1 补了前置声明。算法未变。
//     教材提示：两算法遇到度为 1 的结点会传入空指针，官方答案未考虑该边界，
//     本文件的测试数据均为每个分支结点度为 2 的二叉树。
// ============================================================
#include <cstdlib>
#include <iostream>
using namespace std;

// 二叉树结点的数据类型定义（教材原样）
typedef struct node {
    int weight;
    struct node *left, *right;
} BTree;

int WPL1(BTree *root, int d);               // 前置声明（教材中 WPL 定义在 WPL1 之前）

// ---------------- 方法 1：按 WPL 定义递归 ----------------
// 教材代码：根据 WPL 的定义采用递归算法实现
int WPL(BTree *root) {
    return WPL1(root, 0);
}
// 教材代码：d 为结点深度
int WPL1(BTree *root, int d) {
    if (root->left == NULL && root->right == NULL)
        return (root->weight * d);
    else
        return (WPL1(root->left, d + 1) + WPL1(root->right, d + 1));
}

// ---------------- 方法 2：后序递归累加非叶结点权值 ----------------
// 教材代码：基于递归的后序遍历算法实现（教材函数名同为 WPL，此处记为 WPL2）
int WPL2(BTree *root) {
    int w_l, w_r;
    if (root->left == NULL && root->right == NULL)
        return 0;
    else {
        w_l = WPL2(root->left);             // 计算左子树的 WPL
        w_r = WPL2(root->right);            // 计算右子树的 WPL
        root->weight = root->left->weight + root->right->weight;
                                            // 填写非叶结点的 weight 域
        return (w_l + w_r + root->weight);  // 返回 WPL 值
    }
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
BTree *NewNode(int weight, BTree *left, BTree *right) {
    BTree *p = (BTree *)malloc(sizeof(BTree));
    p->weight = weight;
    p->left = left;
    p->right = right;
    return p;
}

int main() {
    // 构造二叉树：
    //              (0)
    //             /   \
    //           (0)   (0)
    //           / \   / \
    //          1   2 3   4
    // 叶结点权值 1,2,3,4，深度均为 2，WPL = (1+2+3+4)*2 = 20
    BTree *root = NewNode(0,
                          NewNode(0, NewNode(1, NULL, NULL), NewNode(2, NULL, NULL)),
                          NewNode(0, NewNode(3, NULL, NULL), NewNode(4, NULL, NULL)));
    cout << "叶结点权值 1,2,3,4（深度均为 2），期望 WPL = 20" << endl;
    cout << "方法1 WPL(root)  = " << WPL(root) << "（期望 20）" << endl;
    cout << "方法2 WPL2(root) = " << WPL2(root) << "（期望 20）" << endl;
    cout << "方法2 计算后根结点 weight = " << root->weight << "（期望 10 = 1+2+3+4）" << endl;

    // 另一棵：根的左孩子为叶结点 5（深度 1），右子树的两个叶结点为 1、2（深度 2）
    // WPL = 5*1 + 1*2 + 2*2 = 5 + 2 + 4 = 11
    BTree *root2 = NewNode(0,
                           NewNode(5, NULL, NULL),
                           NewNode(0, NewNode(1, NULL, NULL), NewNode(2, NULL, NULL)));
    cout << "叶结点 5（深度 1）、1 和 2（深度 2），期望 WPL = 5*1+1*2+2*2 = 11" << endl;
    cout << "方法1 WPL(root2)  = " << WPL(root2) << "（期望 11）" << endl;
    cout << "方法2 WPL2(root2) = " << WPL2(root2) << "（期望 11）" << endl;

    // 只有根结点的树：根即叶结点，深度 0，WPL = 0
    BTree *root3 = NewNode(7, NULL, NULL);
    cout << "只有根结点（权值 7，深度 0）：WPL = " << WPL(root3)
         << "，WPL2 = " << WPL2(root3) << "（期望 0）" << endl;
    return 0;
}

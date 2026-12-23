// ============================================================
// 文件：5.3_习题07_BiTree_PreNode.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 07 题；答案见 5.3.4 答案与解析（P160-P161）
// 题目：假设二叉树采用二叉链存储结构存储，设计一个算法，求先序遍历序列中第
//       k（1<=k<=二叉树中结点数）个结点的值。
// 算法思想：设置一个全局变量 i（初值为 1）表示进行先序遍历时当前访问的是第几个
//           结点。借用先序遍历的代码模型：b 为空时返回特殊字符 '#'；当 k==i 时
//           返回 b->data；当 k!=i 时先在左子树中递归查找，找到则返回该值，
//           否则继续在右子树中递归查找并返回其结果。
// 时间复杂度：O(n)    空间复杂度：O(h)，h 为树高（递归栈）
// 注：教材中 ch 未声明，此处补上 `ElemType ch;`。全局变量 i 每次调用前需由调用者重置为 1。
// ============================================================
#include <cstdlib>
#include <iostream>
using namespace std;

typedef char ElemType;

typedef struct BiTNode {
    ElemType data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int i = 1;                                  // 遍历序号的全局变量

// 教材代码：本算法查找二叉树先序遍历序列中第 k 个结点的值
ElemType PreNode(BiTree b, int k) {
    if (b == NULL)
        return '#';                         // 空结点，则返回特殊字符
    if (i == k)
        return b->data;                     // 相等，则当前结点即第 k 个结点
    i++;                                    // 下一个结点
    ElemType ch = PreNode(b->lchild, k);    // 左子树中递归寻找
    if (ch != '#')                          // 在左子树中，则返回该值
        return ch;
    ch = PreNode(b->rchild, k);             // 在右子树中递归寻找
    return ch;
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
    // 先序序列：A B D E C F G
    BiTree T = BuildTree("ABD##E##CF##G##");
    cout << "二叉树先序序列为：A B D E C F G" << endl;

    for (int k = 1; k <= 7; k++) {
        i = 1;                              // 每次调用前重置全局序号
        cout << "先序第 " << k << " 个结点的值："
             << PreNode(T, k) << "（期望 " << "ABDECFG"[k - 1] << "）" << endl;
    }
    i = 1;
    cout << "k=8（超出结点数）返回值：" << PreNode(T, 8) << "（期望 #）" << endl;

    // 单支树 A-B-C-D，先序 A B C D
    BiTree T2 = BuildTree("ABCD####");
    cout << "单支树先序序列为：A B C D" << endl;
    for (int k = 1; k <= 4; k++) {
        i = 1;
        cout << "先序第 " << k << " 个结点的值："
             << PreNode(T2, k) << "（期望 " << "ABCD"[k - 1] << "）" << endl;
    }
    return 0;
}

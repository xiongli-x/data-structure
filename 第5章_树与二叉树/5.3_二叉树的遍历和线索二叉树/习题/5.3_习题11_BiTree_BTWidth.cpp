// ============================================================
// 文件：5.3_习题11_BiTree_BTWidth.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 11 题；答案见 5.3.4 答案与解析（P163-P164）
// 题目：假设二叉树采用二叉链表存储结构，设计一个算法，求非空二叉树 b 的宽度
//       （具有结点数最多的那一层的结点数）。
// 算法思想：采用层次遍历的方法求出所有结点的层次，并将所有结点和对应的层次放在
//           一个队列中。然后通过扫描队列求出各层的结点总数，最大的层结点总数即
//           二叉树的宽度。因出队后结点仍需保留在队列中以便求宽度，故队列采用
//           非环形队列。
// 时间复杂度：O(n)    空间复杂度：O(n)
// 注：教材 P163 队列定义 `typedef struct{...}Qu;` 与后文把 Qu 当全局变量使用矛盾（印刷/表述
//     错误），本文件去掉 typedef 直接定义全局变量 Qu；数组容量 MaxSize 补齐。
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

// 注：教材 P163 写作 `typedef struct {...}Qu;` 却又把 Qu 当作全局变量使用（Qu.front、
//     Qu.data 等），二者矛盾无法编译。这里去掉 typedef，直接定义全局变量 Qu。
struct {
    BiTree data[MaxSize];                   // 保存队列中的结点指针
    int level[MaxSize];                     // 保存 data 中相同下标结点的层次
    int front, rear;
} Qu;

// 教材代码：求非空二叉树 b 的宽度
int BTWidth(BiTree b) {
    BiTree p;
    int k, max, i, n;
    Qu.front = Qu.rear = -1;                // 队列为空
    Qu.rear++;
    Qu.data[Qu.rear] = b;                   // 根结点指针入队
    Qu.level[Qu.rear] = 1;                  // 根结点层次为 1
    while (Qu.front < Qu.rear) {
        Qu.front++;                         // 出队
        p = Qu.data[Qu.front];              // 出队结点
        k = Qu.level[Qu.front];             // 出队结点的层次
        if (p->lchild != NULL) {            // 左孩子入队
            Qu.rear++;
            Qu.data[Qu.rear] = p->lchild;
            Qu.level[Qu.rear] = k + 1;
        }
        if (p->rchild != NULL) {            // 右孩子入队
            Qu.rear++;
            Qu.data[Qu.rear] = p->rchild;
            Qu.level[Qu.rear] = k + 1;
        }
    } // while
    max = 0; i = 0;                         // max 保存同一层最多的结点数
    k = 1;                                  // k 表示从第一层开始查找
    while (i <= Qu.rear) {                  // i 扫描队列中所有元素
        n = 0;                              // n 统计第 k 层的结点数
        while (i <= Qu.rear && Qu.level[i] == k) {
            n++;
            i++;
        }
        k = Qu.level[i];
        if (n > max) max = n;               // 保存最大的 n
    }
    return max;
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
    // 满二叉树：        A
    //                 /   \
    //                B     C
    //               / \   / \
    //              D   E F   G
    // 先序 ABD##E##CF##G##；各层结点数 1, 2, 4 -> 宽度 4
    BiTree T1 = BuildTree("ABD##E##CF##G##");
    cout << "满二叉树 A(B(D,E),C(F,G))：BTWidth = " << BTWidth(T1) << "（期望 4）" << endl;

    // 单支树 A-B-C-D，先序 ABCD####；各层结点数 1,1,1,1 -> 宽度 1
    BiTree T2 = BuildTree("ABCD####");
    cout << "单支树 A-B-C-D：BTWidth = " << BTWidth(T2) << "（期望 1）" << endl;

    // A(B(D,E), C)：先序 ABD##E##C##；各层结点数 1, 2, 2 -> 宽度 2
    BiTree T3 = BuildTree("ABD##E##C##");
    cout << "二叉树 A(B(D,E),C)：BTWidth = " << BTWidth(T3) << "（期望 2）" << endl;

    // 单个结点 A：宽度 1
    BiTree T4 = BuildTree("A##");
    cout << "单个结点 A：BTWidth = " << BTWidth(T4) << "（期望 1）" << endl;
    return 0;
}

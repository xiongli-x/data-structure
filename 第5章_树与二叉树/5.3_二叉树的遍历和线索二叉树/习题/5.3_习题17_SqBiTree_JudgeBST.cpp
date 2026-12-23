// ============================================================
// 文件：5.3_习题17_SqBiTree_JudgeBST.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 17 题（2022 统考真题）；答案见 5.3.4 答案与解析（P167-P168）
// 题目：已知非空二叉树 T 的结点值均为正整数，采用顺序存储方式保存，数据结构定义如下：
//       typedef struct { int SqBiTNode[MAX_SIZE]; int ElemNum; } SqBiTree;
//       T 中不存在的结点在数组 SqBiTNode 中用 -1 表示。请设计一个尽可能高效的算法，
//       判定一棵采用这种方式存储的二叉树是否为二叉搜索树，若是，则返回 true，否则
//       返回 false。要求：1) 给出算法的基本设计思想；2) 根据设计思想描述算法。
// 算法思想（解答1）：中序遍历二叉搜索树得到一个升序序列。使用整型变量 val 记录中序
//           遍历过程中已遍历结点的最大值，初值为一个负整数。若当前遍历的结点值小于
//           或等于 val，则算法返回 false；否则将 val 的值更新为当前结点的值。
//           顺序存储中下标 k 的结点，其左孩子下标 2k+1，右孩子下标 2k+2。
// 算法思想（解答2）：从后向前扫描数组，逐一验证结点与子树之间的大小关系。用数组
//           pmin、pmax 记录以各结点为根的子树中的最小值和最大值（初始化为结点自身
//           值）。设下标 k 的结点双亲为 m=(k-1)/2：k 为左孩子时要求双亲值大于左子树
//           最大值 pmax[k]，并令 pmin[m]=pmin[k]；k 为右孩子时要求双亲值小于右子树
//           最小值 pmin[k]，并令 pmax[m]=pmax[k]；否则返回 false。
// 时间复杂度：O(n)    空间复杂度：O(n)（解答1 为 O(h) 递归栈；解答2 为 O(n) 辅助数组）
// 注：教材用 C 的 `#define false 0`、`#define true 1`、`typedef int bool;` 定义布尔类型，
//     在 C++ 中与内建关键字 true/false/bool 冲突，本文件直接使用 C++ 内建 bool 类型，
//     算法未变。
// ============================================================
#include <cstdlib>
#include <iostream>
using namespace std;

#define MAX_SIZE 100                        // MAX_SIZE 为已定义常量
typedef struct {
    int SqBiTNode[MAX_SIZE];                // 保存二叉树结点值的数组
    int ElemNum;                            // 实际占用的数组元素个数
} SqBiTree;

// ---------------- 解答 1：中序遍历判断升序 ----------------
// 教材代码：初始调用时 k 的值是 0，*val 初值应为负整数
bool judgeInOrderBST(SqBiTree bt, int k, int *val) {
    if (k < bt.ElemNum && bt.SqBiTNode[k] != -1) {
        if (!judgeInOrderBST(bt, 2 * k + 1, val)) return false;
        if (bt.SqBiTNode[k] <= *val) return false;
        *val = bt.SqBiTNode[k];
        if (!judgeInOrderBST(bt, 2 * k + 2, val)) return false;
    }
    return true;
}

// ---------------- 解答 2：从后向前扫描数组 ----------------
// 教材代码：验证顺序存储的二叉树是否为二叉搜索树
bool judgeBST(SqBiTree bt) {
    int k, m, *pmin, *pmax;
    pmin = (int *)malloc(sizeof(int) * (bt.ElemNum));
    pmax = (int *)malloc(sizeof(int) * (bt.ElemNum));
    for (k = 0; k < bt.ElemNum; k++)        // 辅助数组初始化
        pmin[k] = pmax[k] = bt.SqBiTNode[k];
    for (k = bt.ElemNum - 1; k > 0; k--) {  // 从最后一个叶结点向根遍历
        if (bt.SqBiTNode[k] != -1) {
            m = (k - 1) / 2;                // 双亲
            if (k % 2 == 1 && bt.SqBiTNode[m] > pmax[k])     // 其为左孩子
                pmin[m] = pmin[k];
            else if (k % 2 == 0 && bt.SqBiTNode[m] < pmin[k]) // 其为右孩子
                pmax[m] = pmax[k];
            else return false;
        }
    }
    return true;
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
// 按题目给出的数组构造 SqBiTree
SqBiTree MakeTree(const int *a, int n) {
    SqBiTree bt;
    for (int i = 0; i < n; i++)
        bt.SqBiTNode[i] = a[i];
    bt.ElemNum = n;
    return bt;
}
void TestTree(const char *name, const int *a, int n, bool expect) {
    SqBiTree bt = MakeTree(a, n);
    int val = -1;                           // 初值为负整数（结点值均为正整数）
    bool r1 = judgeInOrderBST(bt, 0, &val);
    bool r2 = judgeBST(bt);
    cout << name << "：" << endl;
    cout << "  解答1 judgeInOrderBST = " << (r1 ? "true" : "false")
         << "，解答2 judgeBST = " << (r2 ? "true" : "false")
         << "（期望 " << (expect ? "true" : "false") << "）" << endl;
}

int main() {
    // 题目中的 T1：40(25(_, 30(27,_)), 60(_, 80))，中序 25,27,30,40,60,80 升序 -> 是 BST
    int t1[] = {40, 25, 60, -1, 30, -1, 80, -1, -1, 27};
    TestTree("T1 = {40,25,60,-1,30,-1,80,-1,-1,27}，ElemNum=10", t1, 10, true);

    // 题目中的 T2：40(50(_, 30(_, 35)), 60)，左孩子 50 > 40 -> 不是 BST
    int t2[] = {40, 50, 60, -1, 30, -1, -1, -1, -1, -1, 35};
    TestTree("T2 = {40,50,60,-1,30,-1,-1,-1,-1,-1,35}，ElemNum=11", t2, 11, false);

    // 局部满足但更深层违反：40(20(_, 50), 60)，中序 20,50,40,60 非升序 -> 不是 BST
    int t3[] = {40, 20, 60, -1, 50};
    TestTree("T3 = {40,20,60,-1,50}（右子树中的 50 小于祖先 40）", t3, 5, false);

    // 简单 BST：5(3, 8) -> 是 BST
    int t4[] = {5, 3, 8};
    TestTree("T4 = {5,3,8}（简单 BST）", t4, 3, true);

    // 单个结点：7 -> 是 BST
    int t5[] = {7};
    TestTree("T5 = {7}（单个结点）", t5, 1, true);

    // 左孩子不小于根：10(10, 15) -> 不是 BST
    int t6[] = {10, 10, 15};
    TestTree("T6 = {10,10,15}（左孩子等于根）", t6, 3, false);
    return 0;
}

// ============================================================
// 文件：5.3_习题03_BiTree_Btdepth.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 03 题；答案见 5.3.4 答案与解析（P158-P159）
// 题目：假设二叉树采用二叉链表存储结构，设计一个非递归算法求二叉树的高度。
// 算法思想：采用层次遍历，设置变量 level 记录当前结点所在的层数，last 指向当前层
//           的最右结点；每次出队时与 last 比较，若相等则层数加 1，并让 last 指向
//           下一层的最右结点，直到遍历完成，level 即二叉树的高度。
//           （教材另给出递归解法 Btdepth2 供对照。）
// 时间复杂度：O(n)    空间复杂度：O(n)
// 注：教材为伪代码风格，队列 Q 的容量 MaxSize、循环外变量声明已补齐为可编译 C++，算法未变。
// ============================================================
#include <iostream>
using namespace std;

typedef char ElemType;

typedef struct BiTNode {
    ElemType data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

#define MaxSize 100

// 教材代码：采用层次遍历的非递归方法求解二叉树的高度
int Btdepth(BiTree T) {
    if (!T)
        return 0;                           // 树空，高度为 0
    int front = -1, rear = -1;
    int last = 0, level = 0;                // last 指向当前层的最后结点
    BiTree Q[MaxSize];                      // 设置队列 Q，元素是二叉树结点指针且容量足够
    Q[++rear] = T;                          // 将根结点入队
    BiTree p;
    while (front < rear) {                  // 队不空，则循环
        p = Q[++front];                     // 队列元素出队，即正在访问的结点
        if (p->lchild)
            Q[++rear] = p->lchild;          // 左孩子入队
        if (p->rchild)
            Q[++rear] = p->rchild;          // 右孩子入队
        if (front == last) {                // 处理该层的最右结点
            level++;                        // 层数增 1
            last = rear;                    // last 指向下层
        }
    }
    return level;
}

// 教材补充：递归求二叉树高度
int Btdepth2(BiTree T) {
    if (T == NULL)
        return 0;                           // 空树，高度为 0
    int ldep = Btdepth2(T->lchild);         // 左子树高度
    int rdep = Btdepth2(T->rchild);         // 右子树高度
    if (ldep > rdep)
        return ldep + 1;                    // 树的高度为子树最大高度加根结点
    else
        return rdep + 1;
}

// ---------- 以下为测试辅助函数（非教材内容） ----------
// 按先序序列（'#' 表示空结点）建立二叉链表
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
    // 满二叉树：        A
    //                 /   \
    //                B     C
    //               / \   / \
    //              D   E F   G
    // 先序序列：ABD##E##CF##G##
    BiTree T1 = BuildTree("ABD##E##CF##G##");
    cout << "满二叉树（7 个结点）先序序列：ABD##E##CF##G##" << endl;
    cout << "Btdepth（层次遍历非递归）= " << Btdepth(T1) << "（期望 3）" << endl;
    cout << "Btdepth2（递归）          = " << Btdepth2(T1) << "（期望 3）" << endl;

    // 单支树：A-B-C-D（每个结点只有左孩子），先序 ABC####，高度 4
    BiTree T2 = BuildTree("ABCD####");
    cout << "单支树（4 个结点）先序序列：ABCD####" << endl;
    cout << "Btdepth（层次遍历非递归）= " << Btdepth(T2) << "（期望 4）" << endl;
    cout << "Btdepth2（递归）          = " << Btdepth2(T2) << "（期望 4）" << endl;

    // 空树
    BiTree T3 = NULL;
    cout << "空树：Btdepth = " << Btdepth(T3)
         << "，Btdepth2 = " << Btdepth2(T3) << "（期望 0）" << endl;
    return 0;
}

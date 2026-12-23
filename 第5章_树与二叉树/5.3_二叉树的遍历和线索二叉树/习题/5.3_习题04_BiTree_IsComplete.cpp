// ============================================================
// 文件：5.3_习题04_BiTree_IsComplete.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 04 题；答案见 5.3.4 答案与解析（P159）
// 题目：二叉树按二叉链表形式存储，试编写一个判别给定二叉树是否是完全二叉树的算法。
// 算法思想：采用层次遍历算法，将所有结点加入队列（包括空结点）。遇到空结点时，
//           查看其后是否有非空结点，若有，则二叉树不是完全二叉树。
// 时间复杂度：O(n)    空间复杂度：O(n)
// 注：教材中队列操作 InitQueue/EnQueue/DeQueue/IsEmpty 为伪代码，且 IsComplete 内未声明
//     队列 Q 与出队指针 p；本文件按语义补齐为可编译的数组队列 SqQueue（元素为 BiTree，
//     允许入队空指针），并补上 `SqQueue Q; BiTree p;`，算法未变。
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

// ---------- 队列（教材伪代码的补齐实现） ----------
typedef struct {
    BiTree data[MaxSize];
    int front, rear;
} SqQueue;

void InitQueue(SqQueue &Q) {
    Q.front = Q.rear = 0;
}
bool IsEmpty(SqQueue Q) {
    return Q.front == Q.rear;
}
void EnQueue(SqQueue &Q, BiTree p) {
    if (Q.rear < MaxSize)
        Q.data[Q.rear++] = p;
}
void DeQueue(SqQueue &Q, BiTree &p) {
    if (Q.front < Q.rear)
        p = Q.data[Q.front++];
}

// 教材代码：本算法判断给定二叉树是否为完全二叉树
bool IsComplete(BiTree T) {
    SqQueue Q;                              // 教材省略了队列变量 Q 的声明，此处补上
    BiTree p;                               // 教材省略了出队结点指针 p 的声明，此处补上
    InitQueue(Q);
    if (!T)
        return true;                        // 空树为满二叉树
    EnQueue(Q, T);
    while (!IsEmpty(Q)) {
        DeQueue(Q, p);
        if (p) {                            // 结点非空，将其左右子树入队列
            EnQueue(Q, p->lchild);
            EnQueue(Q, p->rchild);
        } else                              // 结点为空，检查其后是否有非空结点
            while (!IsEmpty(Q)) {
                DeQueue(Q, p);
                if (p)                      // 结点非空，则二叉树为非完全二叉树
                    return false;
            }
    }
    return true;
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
    // 完全二叉树：      A
    //                 /   \
    //                B     C
    //               / \   /
    //              D   E F
    // 先序：ABD##E##CF###
    BiTree T1 = BuildTree("ABD##E##CF###");
    cout << "完全二叉树（6 个结点：A(B(D,E), C(F))）: "
         << (IsComplete(T1) ? "是完全二叉树" : "不是完全二叉树") << "（期望 是）" << endl;

    // 满二叉树（也是完全二叉树）：ABD##E##CF##G##
    BiTree T2 = BuildTree("ABD##E##CF##G##");
    cout << "满二叉树（7 个结点）: "
         << (IsComplete(T2) ? "是完全二叉树" : "不是完全二叉树") << "（期望 是）" << endl;

    // 非完全二叉树：    A
    //                 /   \
    //                B     C
    //               /     / \
    //              D     E   F
    // 先序：ABD##CE##F##
    BiTree T3 = BuildTree("ABD##CE##F##");
    cout << "非完全二叉树（B 缺右孩子而 C 有孩子）: "
         << (IsComplete(T3) ? "是完全二叉树" : "不是完全二叉树") << "（期望 不是）" << endl;

    // 只有右孩子的二叉树：A(#, B)
    BiTree T4 = BuildTree("A#B##");
    cout << "只有右孩子的二叉树 A(#,B): "
         << (IsComplete(T4) ? "是完全二叉树" : "不是完全二叉树") << "（期望 不是）" << endl;

    // 空树
    cout << "空树: " << (IsComplete(NULL) ? "是完全二叉树" : "不是完全二叉树") << "（期望 是）" << endl;

    // 单个结点
    BiTree T5 = BuildTree("A##");
    cout << "单个结点 A: " << (IsComplete(T5) ? "是完全二叉树" : "不是完全二叉树") << "（期望 是）" << endl;
    return 0;
}

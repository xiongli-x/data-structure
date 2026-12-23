// ============================================================
// 文件：5.3_习题08_BiTree_DeleteXTree.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.3 本节试题精选
//       二、综合应用题 第 08 题；答案见 5.3.4 答案与解析（P161）
// 题目：已知二叉树以二叉链表存储，编写算法完成：对于树中每个元素值为 x 的结点，
//       删除以它为根的子树，并释放相应的空间。
// 算法思想：删除以元素值 x 为根的子树，只要能删除其左右子树，就可以释放值为 x 的
//           根结点，因此宜采用后序遍历（DeleteXTree）。删除值为 x 的结点，意味着
//           应将其父结点的左（右）孩子指针置空，用层次遍历易于找到某结点的父结点
//           （Search）。本题要求删除树中每个元素值为 x 的结点的子树，因此要遍历
//           完整棵二叉树。
// 时间复杂度：O(n)    空间复杂度：O(n)
// 注：教材中 `BiTree Q[]; //Q是存放二叉树结点指针的队列` 及 InitQueue/EnQueue/DeQueue/
//     IsEmpty 均为伪代码，且出队结点 p 未声明；本文件把 Q 改为结构体队列 SqQueue（元素为
//     BiTree）并补上 `BiTree p;`，调用语句不变，算法未变；
//     教材在根结点值即为 x 时用 exit(0) 直接结束程序，为便于演示改为 return。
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

// 教材代码：删除以 bt 为根的子树
void DeleteXTree(BiTree bt) {
    if (bt) {
        DeleteXTree(bt->lchild);            // 删除 bt 的左子树、右子树
        DeleteXTree(bt->rchild);
        free(bt);                           // 释放被删结点所占的存储空间
    }
}

// 教材代码：在二叉树上查找所有以 x 为元素值的结点，并删除以其为根的子树
void Search(BiTree bt, ElemType x) {
    SqQueue Q;                              // Q 是存放二叉树结点指针的队列，容量足够大
    BiTree p;
    if (bt) {
        if (bt->data == x) {                // 若根结点值为 x，则删除整棵树
            DeleteXTree(bt);
            return;                         // 教材为 exit(0)，此处改为 return 便于演示
        }
        InitQueue(Q);
        EnQueue(Q, bt);
        while (!IsEmpty(Q)) {
            DeQueue(Q, p);
            if (p->lchild) {                // 若左孩子非空
                if (p->lchild->data == x) { // 左子树符合则删除左子树
                    DeleteXTree(p->lchild);
                    p->lchild = NULL;       // 父结点的左孩子置空
                } else
                    EnQueue(Q, p->lchild);  // 左子树入队列
            }
            if (p->rchild) {                // 若右孩子非空
                if (p->rchild->data == x) { // 右子树符合则删除右子树
                    DeleteXTree(p->rchild);
                    p->rchild = NULL;       // 父结点的右孩子置空
                } else
                    EnQueue(Q, p->rchild);  // 右子树入队列
            }
        }
    }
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
void PreOrder(BiTree T) {
    if (T) {
        cout << T->data << " ";
        PreOrder(T->lchild);
        PreOrder(T->rchild);
    }
}

int main() {
    // 二叉树：            A
    //                   /   \
    //                  B     C
    //                 / \   / \
    //                D   E D   G
    // 先序 ABD##E##CD##G##，树中有两个值为 D 的结点
    BiTree T = BuildTree("ABD##E##CD##G##");
    cout << "原二叉树先序："; PreOrder(T); cout << endl;

    Search(T, 'D');
    cout << "删除所有值为 D 的结点子树后先序："; PreOrder(T);
    cout << "（期望 A B E C G）" << endl;

    // 删除值为 C 的结点（C 及其子树 F、G 一并释放）
    // 树：A(B(D,E), C(F,G))，先序 ABD##E##CF##G##
    BiTree T2 = BuildTree("ABD##E##CF##G##");
    cout << "原二叉树先序："; PreOrder(T2); cout << endl;
    Search(T2, 'C');
    cout << "删除值为 C 的结点子树后先序："; PreOrder(T2);
    cout << "（期望 A B D E）" << endl;

    // 树中没有值为 Z 的结点，树保持不变
    BiTree T3 = BuildTree("ABD##E##CF##G##");
    Search(T3, 'Z');
    cout << "删除不存在的值 Z 后先序："; PreOrder(T3);
    cout << "（期望 A B D E C F G）" << endl;
    return 0;
}

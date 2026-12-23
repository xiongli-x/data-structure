// ============================================================
// 文件：5.3.1_BiTree_LevelOrder.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.3.1 二叉树的遍历（P142）
// 内容：二叉树的层次遍历（LevelOrder），借助一个辅助队列实现
// 说明：先将根结点入队，随后不断出队并访问队头结点，同时将其存在的左右孩子
//       依次加入队尾，直至队列为空。
//       教材调用 visit(p) 时传入的是结点指针，故 visit 定义为接收 BiTree（结点指针）。
//       教材代码中的队列操作 InitQueue/EnQueue/DeQueue/IsEmpty 按抽象数据类型给出，
//       此处用循环队列（顺序队列）补齐最小可编译实现。
//       示例树取教材图 5.10 的二叉树，层次遍历序列为 12345678。
// 时间复杂度：O(n)   空间复杂度：O(n)（辅助队列）
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;   // 教材用 ElemType 泛指元素类型，这里取 int

#define MaxSize 50

typedef struct BiTNode{             //定义二叉树结点类型
    ElemType data;                  //数据域
    struct BiTNode *lchild,*rchild; //分别指向左右孩子的指针
}BiTNode,*BiTree;

// 辅助队列（循环队列，存储结点指针）
typedef struct{
    BiTree data[MaxSize];
    int front,rear;
}SqQueue;

// 辅助函数：访问结点（输出结点数据）
void visit(BiTree T){
    cout << T->data << " ";
}

// 辅助函数：初始化队列
void InitQueue(SqQueue &Q){
    Q.front = Q.rear = 0;
}

// 辅助函数：判断队列是否为空
bool IsEmpty(SqQueue Q){
    return Q.front == Q.rear;
}

// 辅助函数：入队
bool EnQueue(SqQueue &Q, BiTree x){
    if((Q.rear + 1) % MaxSize == Q.front) return false;   //队列已满
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MaxSize;
    return true;
}

// 辅助函数：出队
bool DeQueue(SqQueue &Q, BiTree &x){
    if(Q.front == Q.rear) return false;                   //队列为空
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxSize;
    return true;
}

// 教材代码：二叉树的层次遍历算法
void LevelOrder(BiTree T){
    SqQueue Q;
    InitQueue(Q);                   //初始化辅助队列
    BiTree p;
    EnQueue(Q,T);                   //将根结点入队
    while(!IsEmpty(Q)){             //队列不空则循环
        DeQueue(Q,p);               //队头结点出队
        visit(p);                   //访问出队结点
        if(p->lchild!=NULL)
            EnQueue(Q,p->lchild);   //若左孩子不空，则左孩子入队
        if(p->rchild!=NULL)
            EnQueue(Q,p->rchild);   //若右孩子不空，则右孩子入队
    }
}

// 辅助函数：新建一个结点
BiTNode *NewNode(ElemType e){
    BiTNode *p = new BiTNode;
    p->data = e;
    p->lchild = NULL;
    p->rchild = NULL;
    return p;
}

int main(){
    // 构造教材图 5.10 的二叉树：
    //          1
    //        /   \
    //       2     3
    //      / \   / \
    //     4   5 6   7
    //    /
    //   8
    BiTree T = NewNode(1);
    T->lchild = NewNode(2);
    T->rchild = NewNode(3);
    T->lchild->lchild = NewNode(4);
    T->lchild->rchild = NewNode(5);
    T->rchild->lchild = NewNode(6);
    T->rchild->rchild = NewNode(7);
    T->lchild->lchild->lchild = NewNode(8);

    cout << "层次遍历序列：";
    LevelOrder(T);
    cout << endl;
    cout << "（按 1,2,3,4,5,6,7,8 的次序从上到下、从左到右访问）" << endl;

    return 0;
}

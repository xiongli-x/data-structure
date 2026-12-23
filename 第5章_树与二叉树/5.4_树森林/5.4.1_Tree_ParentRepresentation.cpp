// ============================================================
// 文件：5.4.1_Tree_ParentRepresentation.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.4.1 树的存储结构（P168-P169）
//       （1. 双亲表示法，代码框跨 P168-P169）
// 内容：树的双亲表示法存储结构定义（PTNode、PTree）
// 说明：双亲表示法用一组连续存储空间（数组）存放树中所有结点，每个结点除数据域外，
//       增设一个 parent 域，用于指示其双亲结点在数组中的下标；根结点下标为 0，
//       其双亲域设为 -1，表示无双亲。数组下标即结点编号。
// 时间复杂度：查找某结点的双亲 O(1)（按数组下标定位）
// ============================================================
#include <iostream>
#include <iomanip>
using namespace std;

typedef char ElemType;

// ---------- 教材代码：树的双亲表示法存储结构定义（P168-P169） ----------
#define MAX_TREE_SIZE 100   //树中最多结点数
typedef struct{             //树的结点定义
    ElemType data;          //数据元素
    int parent;             //双亲位置域
}PTNode;
typedef struct{             //树的类型定义
    PTNode nodes[MAX_TREE_SIZE]; //双亲表示
    int n;                  //结点数
}PTree;

int main() {
    PTree T;
    T.n = 10;
    // 按图 5.20 的树构造：R 为根；A、B、C 是 R 的孩子；
    // D、E 是 A 的孩子；F 是 C 的孩子；G、H、K 是 F 的孩子
    const char name[] = {'R', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'K'};
    const int  par[]  = {-1,   0,   0,   0,   1,   1,   3,   6,   6,   6};
    for (int i = 0; i < T.n; i++) {
        T.nodes[i].data = name[i];
        T.nodes[i].parent = par[i];
    }

    cout << "树的双亲表示（共 " << T.n << " 个结点）：" << endl;
    cout << "下标  data  parent" << endl;
    for (int i = 0; i < T.n; i++) {
        cout << setw(3) << i << setw(7) << T.nodes[i].data
             << setw(7) << T.nodes[i].parent << endl;
    }

    // 利用 parent 域高效查找某结点的双亲：下标即编号
    int k = 6;   // 结点 F
    int p = T.nodes[k].parent;
    cout << "结点 " << T.nodes[k].data << " 的双亲下标为 " << p
         << "，即结点 " << T.nodes[p].data
         << "（双亲域直接记录下标，查找双亲非常高效）" << endl;
    return 0;
}

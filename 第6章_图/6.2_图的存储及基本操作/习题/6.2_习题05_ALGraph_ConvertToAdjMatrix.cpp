// ============================================================
// 文件：6.2_习题05_ALGraph_ConvertToAdjMatrix.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.2.6 本节试题精选
//       二、综合应用题 第 05 题；答案见 6.2.7 答案与解析（P212-P213）
// 题目：写出从图的邻接表表示转换成邻接矩阵表示的算法。
// 算法思想：设图的顶点分别存储在数组 v[n] 中。首先初始化邻接矩阵。遍历邻接表，
//           在依次遍历顶点 v[i] 的边链表时，修改邻接矩阵的第 i 行的元素值。
//           若链表边结点的值为 j，则置 arcs[i][j]=1。遍历完邻接表时，整个
//           转换过程结束。此算法对于无向图、有向图均适用。
// 时间复杂度：O(n + e)    空间复杂度：O(1)（除邻接矩阵外的辅助空间）
// 注：教材 P213 印刷有误，参数声明为引用 ALGraph &G，代码体内却写作 G->v[i]，
//     已统一修正为 G.v[i]；另教材代码中 n、i、p 未声明，已补齐声明
//     （int i, n = G.vexnum;  ArcNode *p;）。
// ============================================================
#include <iostream>
using namespace std;

#define MaxVertexNum 100            //图中顶点数目的最大值
#define M 10                        //邻接矩阵行数的上限
#define N 10                        //邻接矩阵列数的上限

typedef char VertexType;            //顶点数据类型
typedef struct ArcNode {            //边表结点
    int adjvex;                     //该弧所指向的顶点的位置
    struct ArcNode *nextarc;        //指向下一条弧的指针
} ArcNode;
typedef struct VNode {              //顶点表结点
    VertexType data;                //顶点信息
    ArcNode *firstarc;              //指向第一条依附该顶点的弧的指针
} VNode, AdjList[MaxVertexNum];
typedef struct {
    AdjList v;                      //邻接表（顶点数组 v）
    int vexnum, arcnum;             //图的顶点数和弧数
} ALGraph;

void Convert(ALGraph &G, int arcs[M][N]) {
    //此算法将邻接表方式表示的图 G 转换为邻接矩阵 arcs
    int i, n = G.vexnum;
    ArcNode *p;
    for (i = 0; i < n; i++) {               //依次遍历各顶点表结点为头的边链表
        p = (G.v[i]).firstarc;              //取出顶点 i 的第一条出边
        while (p != NULL) {                 //遍历边链表
            arcs[i][p->adjvex] = 1;
            p = p->nextarc;                 //取下一条出边
        }                                   //while
    }                                       //for
}

// 辅助函数：在顶点 u 的边表头部插入邻接点 v
void AddArc(ALGraph &G, int u, int v) {
    ArcNode *s = new ArcNode;
    s->adjvex = v;
    s->nextarc = G.v[u].firstarc;
    G.v[u].firstarc = s;
    G.arcnum++;
}

int main() {
    ALGraph G;
    G.vexnum = 4;
    G.arcnum = 0;
    for (int i = 0; i < G.vexnum; i++) {
        G.v[i].data = char('A' + i);
        G.v[i].firstarc = NULL;
    }
    // 有向图的弧：A->B、A->C、B->C、C->A、C->D、D->C
    AddArc(G, 0, 1);
    AddArc(G, 0, 2);
    AddArc(G, 1, 2);
    AddArc(G, 2, 0);
    AddArc(G, 2, 3);
    AddArc(G, 3, 2);

    cout << "邻接表表示的图 G：" << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  " << G.v[i].data << " -> ";
        for (ArcNode *p = G.v[i].firstarc; p != NULL; p = p->nextarc)
            cout << G.v[p->adjvex].data << " ";
        cout << "^" << endl;
    }

    int arcs[M][N];
    for (int i = 0; i < M; i++)             //首先初始化邻接矩阵
        for (int j = 0; j < N; j++)
            arcs[i][j] = 0;
    Convert(G, arcs);

    cout << "转换后的邻接矩阵：" << endl;
    cout << "    ";
    for (int j = 0; j < G.vexnum; j++) cout << G.v[j].data << " ";
    cout << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << "  " << G.v[i].data << " ";
        for (int j = 0; j < G.vexnum; j++)
            cout << arcs[i][j] << " ";
        cout << endl;
    }
    return 0;
}

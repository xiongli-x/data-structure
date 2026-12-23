// ============================================================
// 文件：6.4.5_CriticalPath.cpp
// 来源：王道《2027年数据结构考研复习指导》第6章 6.4.5 关键路径（P235-P236）
// 内容：AOE 网求解关键路径（事件最早/最迟发生时间 ve、vl；活动最早/最迟开始时间 e、l 及时间余量 d）
// 关键参量（教材 P235-P236）：
//   事件 vk 的最早发生时间 ve(k)：ve(源点)=0，ve(k)=Max(ve(j)+Weight(vj,vk))（vk 是 vj 的任意后继）
//   事件 vk 的最迟发生时间 vl(k)：vl(汇点)=ve(汇点)，vl(k)=Min(vl(j)-Weight(vk,vj))（vj 是 vk 的任意后继）
//   活动 ai 的最早开始时间 e(i)：若 <vk,vj> 表示活动 ai，则 e(i)=ve(k)
//   活动 ai 的最迟开始时间 l(i)：若 <vk,vj> 表示活动 ai，则 l(i)=vl(j)-Weight(vk,vj)
//   活动 ai 的时间余量 d(i)=l(i)-e(i)，d(i)=0（即 l(i)=e(i)）的活动为关键活动
// 算法步骤（教材 P236）：
//   ① 从源点出发，令 ve(源点)=0，按拓扑有序求其余顶点的最早发生时间 ve()
//   ② 从汇点出发，令 vl(汇点)=ve(汇点)，按逆拓扑有序求其余顶点的最迟发生时间 vl()
//   ③ 根据各顶点的 ve() 值，求所有弧的最早开始时间 e()
//   ④ 根据各顶点的 vl() 值，求所有弧的最迟开始时间 l()
//   ⑤ 求 AOE 网中所有活动的时间余量 d()，找出所有 d()=0 的活动构成关键路径
// 时间复杂度：O(|V|^2)（邻接矩阵存储）   空间复杂度：O(|V|+|E|)
// 注：教材 P235-P236 只给出递推公式、注意框与上述步骤（无代码框），
//     此文件按步骤逐条实现（邻接矩阵存储带权有向图）。
// ============================================================
#include <iostream>
using namespace std;

typedef int VertexType;
typedef int EdgeType;

#define MaxVertexNum 100
#define MaxEdgeNum 100
#define INF 0x3f3f3f3f          // 表示 ∞

typedef struct {
    VertexType Vex[MaxVertexNum];                  // 顶点表（存放顶点编号 1~n）
    EdgeType Edge[MaxVertexNum][MaxVertexNum];     // 邻接矩阵，Edge[u][v]：有向边 <u,v> 的权值
    int vexnum, arcnum;                            // 图的当前顶点数和弧数
} MGraph;

bool CriticalPath(MGraph G) {
    int n = G.vexnum;
    int ve[MaxVertexNum], vl[MaxVertexNum], topo[MaxVertexNum];

    // ---------- ① 从源点出发，令 ve(源点)=0，按拓扑有序求其余顶点的最早发生时间 ve() ----------
    int indeg[MaxVertexNum];
    for (int i = 0; i < n; i++) {
        indeg[i] = 0;
        ve[i] = 0;                              // ① 初始时，令 ve[1...n]=0
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && G.Edge[i][j] < INF)
                indeg[j]++;
    bool done[MaxVertexNum];
    for (int i = 0; i < n; i++)
        done[i] = false;
    int order = 0;                              // 已输出的顶点数
    for (int k = 0; k < n; k++) {
        int u = -1;                             // 选出一个入度为 0 的顶点
        for (int i = 0; i < n; i++)
            if (!done[i] && indeg[i] == 0) {
                u = i;
                break;
            }
        if (u == -1)                            // 尚有顶点未输出，说明 AOE 网中有回路
            return false;
        done[u] = true;
        topo[order++] = u;                      // 按拓扑有序记录顶点
        for (int v = 0; v < n; v++)
            if (u != v && G.Edge[u][v] < INF) {
                indeg[v]--;
                // 若 ve[u]+Weight(u,v)>ve[v]，则更新 ve[v]=ve[u]+Weight(u,v)
                if (ve[u] + G.Edge[u][v] > ve[v])
                    ve[v] = ve[u] + G.Edge[u][v];
            }
    }

    // ---------- ② 从汇点出发，令 vl(汇点)=ve(汇点)，按逆拓扑有序求其余顶点的最迟发生时间 vl() ----------
    int sink = topo[n - 1];                     // 汇点：唯一出度为 0 的顶点
    for (int i = 0; i < n; i++)
        vl[i] = ve[sink];                       // 初始时，令 vl[1...n]=ve[汇点]
    for (int k = n - 1; k >= 0; k--) {
        int u = topo[k];                        // 依次弹出栈顶顶点 vj
        for (int v = 0; v < n; v++)
            if (u != v && G.Edge[u][v] < INF) {
                // 若 vl[v]-Weight(u,v)<vl[u]，则更新 vl[u]=vl[v]-Weight(u,v)
                if (vl[v] - G.Edge[u][v] < vl[u])
                    vl[u] = vl[v] - G.Edge[u][v];
            }
    }

    // 输出各顶点（事件）的 ve 与 vl
    cout << "各事件（顶点）的最早发生时间 ve 和最迟发生时间 vl：" << endl;
    cout << "  顶点    ";
    for (int i = 0; i < n; i++) cout << "v" << G.Vex[i] << "  ";
    cout << endl << "  ve(i)   ";
    for (int i = 0; i < n; i++) cout << ve[i] << "   ";
    cout << endl << "  vl(i)   ";
    for (int i = 0; i < n; i++) cout << vl[i] << "   ";
    cout << endl;

    // ---------- ③④⑤ 遍历所有弧（活动），求 e(i)、l(i)、d(i)=l(i)-e(i) ----------
    int au[MaxEdgeNum], av[MaxEdgeNum];
    int e[MaxEdgeNum], l[MaxEdgeNum];
    int m = 0;
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++)
            if (u != v && G.Edge[u][v] < INF) {
                au[m] = u;                                  // 弧的起点
                av[m] = v;                                  // 弧的终点
                e[m] = ve[u];                               // ③ e(i)=ve(起点)
                l[m] = vl[v] - G.Edge[u][v];                // ④ l(i)=vl(终点)-Weight(起点,终点)
                m++;
            }

    cout << endl << "各活动（弧）的 e、l 及时间余量 d=l-e：" << endl;
    cout << "  活动      ";
    for (int i = 0; i < m; i++) cout << "a" << i + 1 << "   ";
    cout << endl << "  弧        ";
    for (int i = 0; i < m; i++) cout << "v" << G.Vex[au[i]] << "→v" << G.Vex[av[i]] << " ";
    cout << endl << "  e(i)      ";
    for (int i = 0; i < m; i++) cout << e[i] << "    ";
    cout << endl << "  l(i)      ";
    for (int i = 0; i < m; i++) cout << l[i] << "    ";
    cout << endl << "  d(i)=l-e  ";
    for (int i = 0; i < m; i++) cout << l[i] - e[i] << "    ";
    cout << endl;

    // ⑤ 找出所有 d(i)=0 的活动，即关键活动
    cout << endl << "关键活动（d(i)=0）：";
    for (int i = 0; i < m; i++)
        if (l[i] - e[i] == 0)
            cout << "a" << i + 1 << "(v" << G.Vex[au[i]] << "→v" << G.Vex[av[i]] << ") ";
    cout << endl;

    // 由关键活动依次连接得到关键路径（从源点出发，沿 e(i)=l(i) 的弧走到汇点）
    int cur = topo[0];                          // 源点
    cout << "关键路径：v" << G.Vex[cur];
    while (cur != sink) {
        int next = -1, ai = -1;
        for (int i = 0; i < m; i++)
            if (au[i] == cur && l[i] == e[i]) { // 从当前顶点出发的关键活动
                next = av[i];
                ai = i;
                break;
            }
        if (next == -1)
            break;
        cout << " —a" << ai + 1 << "→ v" << G.Vex[next];
        cur = next;
    }
    cout << "（路径长度 " << ve[sink] << "）" << endl;
    return true;
}

// 教学示例：图 6.23 的 AOE 网（6 个顶点 v1~v6，8 个活动 a1~a8）
//   a1=<v1,v2>=3  a2=<v1,v3>=2  a3=<v2,v4>=2  a4=<v2,v5>=3
//   a5=<v3,v4>=4  a6=<v3,v6>=3  a7=<v4,v6>=2  a8=<v5,v6>=1
void CreateGraph(MGraph &G) {
    int n = 6;
    G.vexnum = n;
    G.arcnum = 0;
    for (int i = 0; i < n; i++)
        G.Vex[i] = i + 1;                       // 顶点编号 v1~v6
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            G.Edge[i][j] = (i == j) ? 0 : INF;
    int arcs[8][3] = {                          // {起点序号, 终点序号, 权值}，顶点序号从 1 开始
        {1, 2, 3}, {1, 3, 2}, {2, 4, 2}, {2, 5, 3},
        {3, 4, 4}, {3, 6, 3}, {4, 6, 2}, {5, 6, 1}
    };
    for (int k = 0; k < 8; k++) {
        int u = arcs[k][0] - 1, v = arcs[k][1] - 1, w = arcs[k][2];
        G.Edge[u][v] = w;                       // 有向边 <u,v>
        G.arcnum++;
    }
}

void PrintGraph(MGraph G) {
    cout << "AOE 网 G（6 个顶点 v1~v6，8 个活动 a1~a8）：" << endl;
    int idx = 0;
    for (int i = 0; i < G.vexnum; i++)
        for (int j = 0; j < G.vexnum; j++)
            if (i != j && G.Edge[i][j] < INF) {
                idx++;
                cout << "  a" << idx << " = <v" << G.Vex[i] << ",v" << G.Vex[j] << ">，持续时间 "
                     << G.Edge[i][j] << endl;
            }
}

int main() {
    MGraph G;
    CreateGraph(G);
    PrintGraph(G);

    cout << endl << "CriticalPath(G) 执行过程：" << endl;
    bool ok = CriticalPath(G);
    cout << "返回值：" << (ok ? "true（求解成功）" : "false（网中有回路）") << endl;
    return 0;
}

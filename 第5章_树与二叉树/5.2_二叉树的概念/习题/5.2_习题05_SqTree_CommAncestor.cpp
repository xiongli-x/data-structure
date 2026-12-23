// ============================================================
// 文件：5.2_习题05_SqTree_CommAncestor.cpp
// 来源：王道《2027年数据结构考研复习指导》第5章 5.2.3 本节试题精选
//      二、综合应用题 第 05 题；答案见 5.2.4 答案与解析（P138-P140）
// 题目：已知一棵二叉树按顺序存储结构进行存储，设计一个算法，求编号分别为 i 和 j
//       的两个结点的最近的公共祖先结点的值。
// 算法思想：顺序存储时任意结点 i 的双亲结点编号为 i/2。若 i>j，则结点 i 所在层次
//           不低于 j，令 i=i/2 向上找 i 的祖先；若 j>i，令 j=j/2 向上找 j 的祖先；
//           两编号不同时循环，直到 i==j，此时 T[i] 即最近公共祖先结点的值。
// 时间复杂度：O(log n)（即 O(h)，树高）   空间复杂度：O(1)
// 注：教材 P139-P140 的代码只在 if(T[i]!='#'&&T[j]!='#') 分支内 return T[i]，
//     结点不存在的分支没有返回值；此处补充 return '#' 使函数在所有路径均有返回值，
//     算法逻辑不变。
// ============================================================
#include <iostream>
using namespace std;

#define MaxSize 100

typedef char ElemType;              // 顺序存储中结点值用字符表示，'#' 表示空结点
typedef ElemType SqTree[MaxSize];   // 顺序存储的二叉树（约定从数组下标 1 开始存储）

// 教材代码：在二叉树中查找结点 i 和结点 j 的最近公共祖先结点
ElemType Comm_Ancestor(SqTree T,int i,int j){
//本算法在二叉树中查找结点 i 和结点 j 的最近公共祖先结点
    if(T[i]!='#'&&T[j]!='#'){          //结点存在
        while(i!=j){                    //两个编号不同时循环
            if(i>j)
                i=i/2;                  //向上找 i 的祖先
            else
                j=j/2;                  //向上找 j 的祖先
        }
        return T[i];
    }
    return '#';                        //结点不存在，返回空结点标记
}

// 辅助函数：按层序序列（下标 1 开始）填充顺序存储的二叉树，其余位置置 '#'
void BuildSqTree(SqTree T, const char *levelOrder) {
    for (int i = 0; i < MaxSize; i++) T[i] = '#';
    for (int i = 0; levelOrder[i] != '\0'; i++)
        T[i + 1] = levelOrder[i];
}

void Test(int i, int j, ElemType ans) {
    cout << "结点 " << i << " 与结点 " << j << " 的最近公共祖先结点值为：";
    if (ans == '#')
        cout << "不存在（结点不存在）" << endl;
    else
        cout << ans << endl;
}

int main() {
    // 例 1：7 个结点的完全二叉树，层序为 A B C D E F G
    //              A(1)
    //            /      \
    //         B(2)      C(3)
    //        /    \     /    \
    //      D(4)  E(5) F(6)  G(7)
    SqTree T1;
    BuildSqTree(T1, "ABCDEFG");
    cout << "例 1：完全二叉树层序序列为 ABCDEFG（编号 1~7）" << endl;
    Test(4, 5, Comm_Ancestor(T1, 4, 5));    // 4->2, 5->2，公共祖先为 2（B）
    Test(4, 7, Comm_Ancestor(T1, 4, 7));    // 4->2->1, 7->3->1，最近公共祖先为 1（A）
    Test(6, 7, Comm_Ancestor(T1, 6, 7));    // 6->3, 7->3，公共祖先为 3（C）
    Test(2, 5, Comm_Ancestor(T1, 2, 5));    // 5->2，公共祖先为 2（B）
    cout << endl;

    // 例 2：一般二叉树（存在空结点），按顺序存储
    //            A(1)
    //          /      \
    //       B(2)      C(3)
    //                /
    //             D(6)
    // 数组：T[1]=A T[2]=B T[3]=C T[4]='#' T[5]='#' T[6]=D
    SqTree T2;
    BuildSqTree(T2, "ABC##D");
    cout << "例 2：一般二叉树 T[1]=A T[2]=B T[3]=C T[4]='#' T[5]='#' T[6]=D" << endl;
    Test(2, 6, Comm_Ancestor(T2, 2, 6));    // 6->3->1, 2->1，最近公共祖先为 1（A）
    Test(3, 6, Comm_Ancestor(T2, 3, 6));    // 6->3，公共祖先为 3（C）
    Test(4, 6, Comm_Ancestor(T2, 4, 6));    // 结点 4 不存在
    return 0;
}

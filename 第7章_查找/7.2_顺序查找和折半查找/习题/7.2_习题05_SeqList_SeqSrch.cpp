// ============================================================
// 文件：7.2_习题05_SeqList_SeqSrch.cpp
// 来源：王道《2027年数据结构考研复习指导》第7章 7.2.4 本节试题精选
//       二、综合应用题 第 05 题；答案见 7.2.5 答案与解析（P277-P278）
// 内容：顺序结构线性表上的顺序检索（找到的结点与其前驱交换）SeqSrch
// 题目：线性表中各结点的检索概率不等时，可用如下策略提高顺序检索的效率：
//       若找到指定的结点，则将该结点和其前驱结点（若存在）交换，使得经常被
//       检索的结点尽量位于表的前端。试设计在顺序结构和链式结构的线性表上
//       实现上述策略的顺序检索算法。
// 算法思想：检索时先可从表头开始向后顺序扫描，若找到指定的结点，则将该结点
//           和其前趋结点（若存在）交换。
// 时间复杂度：O(n)    空间复杂度：O(1)
// 注：教材 P277 印刷有误，函数体内使用的表长 n 与临时变量 temp 未定义，
//     此处补充全局表长 n 与局部变量 RcdType temp；链表实现教材只给出思路，
//     未给出代码（“请读者自行思考”），故本文件仅含顺序表实现。
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct {
    ElemType key;
} RcdType;

int n;                          // 线性表的长度（教材代码中直接使用 n，此处补为全局变量）

int SeqSrch(RcdType R[],ElemType k){
    //顺序查找线性表，找到后和其前面的元素交换
    int i=0;
    while((R[i].key!=k) && (i<n))
        i++;                                //从前向后顺序查找指定结点
    if(i<n && i>0){                         //若找到，则交换
        RcdType temp=R[i];R[i]=R[i-1];R[i-1]=temp;
        return --i;                         //交换成功，返回交换后的位置
    }
    else return -1;                         //交换失败
}

void Print(const RcdType R[]) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i) cout << ", ";
        cout << R[i].key;
    }
    cout << "]" << endl;
}

int main() {
    RcdType R[MaxSize + 1];     // 多留一个单元，防止教材循环条件先访问 R[i] 再判 i<n 时越界读
    ElemType init[] = {30, 10, 50, 20, 40, 60};
    n = sizeof(init) / sizeof(init[0]);
    for (int i = 0; i <= MaxSize; i++) R[i].key = 0;
    for (int i = 0; i < n; i++) R[i].key = init[i];

    cout << "初始表：";
    Print(R);

    int k = 20;
    int pos = SeqSrch(R, k);
    cout << "检索 " << k << "：返回值 " << pos << "，被检索结点已与前驱交换，表变为 ";
    Print(R);

    k = 10;
    pos = SeqSrch(R, k);
    cout << "检索 " << k << "：返回值 " << pos << "，被检索结点已与前驱交换，表变为 ";
    Print(R);

    k = 99;
    pos = SeqSrch(R, k);
    cout << "检索 " << k << "（不存在）：返回值 " << pos << "（查找失败），表不变 ";
    Print(R);
    return 0;
}

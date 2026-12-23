// ============================================================
// 文件：2.2_习题14_SqList_FindMinofTrip.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 14 题；答案见 2.2.4 答案与解析（P29-P30）
// 内容：三个升序数组 + 求三元组最小距离 findMinofTrip
// 题目：【2020 统考真题】定义三元组 (a,b,c)（a,b,c 均为整数）的距离
//       D=|a-b|+|b-c|+|c-a|。给定 3 个非空整数集合 S1、S2 和 S3，按升序分别存储在
//       3 个数组中。请设计一个尽可能高效的算法，计算并输出所有可能的三元组
//       (a,b,c)（a∈S1, b∈S2, c∈S3）中的最小距离。例如 S1={-1,0,9}，
//       S2={-25,-10,10,11}，S3={2,9,17,30,41}，则最小距离为 2，相应的三元组为
//       (9,10,9)。
// 算法思想：
//   ① 使用 D_min 记录所有已处理的三元组的最小距离，初值为一个足够大的整数。
//   ② 集合 S1、S2 和 S3 分别保存在数组 A、B、C 中。数组的下标变量 i=j=k=0，当
//      i<|S1|、j<|S2| 且 k<|S3|（|Si| 表示集合 Si 中的元素个数），循环执行下面的 a)~c)。
//      a) 计算 (A[i], B[j], C[k]) 的距离 D；（计算 D）
//      b) 若 D < D_min，则 D_min = D；（更新 D）
//      c) 将 A[i]、B[j]、C[k] 中的最小值下标 +1；（对照分析：最小值为 a，最大值为 c，
//         这里 c 不变而更新 a，试图寻找更小的距离 D）
//   ③ 输出 D_min，结束。
// 时间复杂度：O(n)（设 n=|S1|+|S2|+|S3|）    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

#define INT_MAX 0x7fffffff

int abs_(int a) { // 计算绝对值
    if (a < 0) return -a;
    else return a;
}

bool xls_min(int a, int b, int c) { // a 是否是三个数中的最小值
    if (a <= b && a <= c) return true;
    return false;
}

int findMinofTrip(int A[], int n, int B[], int m, int C[], int p) {
    // D_min 用于记录三元组的最小距离，初值赋为 INT_MAX
    int i = 0, j = 0, k = 0, D_min = INT_MAX, D;
    while (i < n && j < m && k < p && D_min > 0) {
        D = abs_(A[i] - B[j]) + abs_(B[j] - C[k]) + abs_(C[k] - A[i]); // 计算 D
        if (D < D_min) D_min = D;       // 更新 D
        if (xls_min(A[i], B[j], C[k]))  i++; // 更新 a
        else if (xls_min(B[j], C[k], A[i])) j++;
        else k++;
    }
    return D_min;
}

void Print(int A[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        if (i) cout << ",";
        cout << A[i];
    }
    cout << "}";
}

int main() {
    // 教材示例：S1={-1,0,9}，S2={-25,-10,10,11}，S3={2,9,17,30,41}
    int S1[] = {-1, 0, 9};
    int S2[] = {-25, -10, 10, 11};
    int S3[] = {2, 9, 17, 30, 41};
    cout << "S1="; Print(S1, 3);
    cout << "，S2="; Print(S2, 4);
    cout << "，S3="; Print(S3, 5);
    cout << "，最小距离为：" << findMinofTrip(S1, 3, S2, 4, S3, 5) << endl;

    // 单元素集合：D=|1-2|+|2-3|+|3-1|=1+1+2=4
    int A[] = {1}, B[] = {2}, C[] = {3};
    cout << "A={1}，B={2}，C={3}，最小距离为：" << findMinofTrip(A, 1, B, 1, C, 1) << endl;
    return 0;
}

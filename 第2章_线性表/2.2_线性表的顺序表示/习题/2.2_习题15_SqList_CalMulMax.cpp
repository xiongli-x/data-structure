// ============================================================
// 文件：2.2_习题15_SqList_CalMulMax.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 15 题；答案见 2.2.4 答案与解析（P30）
// 内容：一维整型数组 + 计算乘积最大值 calMulMax
// 题目：【2025 统考真题】有两个长度均为 n 的一维整型数组 A 和 res，对数组 A 中的每个
//       元素 A[i]，计算 A[i] 与 A[j]（0≤i≤j≤n-1）乘积的最大值，并将其保存到 res[i]
//       中。例如，当 A[]={1,4,-9,6} 时，得到 res[]={6,24,81,36}。现给定数组 A，设计
//       一个在时间和空间上尽可能高效的算法 calMulMax，求 res 中各元素的值。函数原型为
//       void calMulMax(int A[], int res[], int n)。
// 算法思想：从后向前扫描一遍数组 A，对每个 A[i]（0≤i≤n-1），分别找到从 A[n-1] 到
//           A[i] 中的最大值 Max 和最小值 Min。然后分以下情况进行处理：
//           ① 若 A[i]≥0，则 A[i] 与 Max 相乘；
//           ② 若 A[i]<0，则 A[i] 与 Min 相乘。
//           相乘的结果保存在 res[i] 中。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

void calMulMax(int A[], int res[], int n)
{
    int i, Max, Min;
    Max = Min = A[n - 1];
    for (i = n - 1; i >= 0; i--)        // 从后向前扫描一趟数组 A
    {
        if (A[i] > Max) Max = A[i];
        else if (A[i] < Min) Min = A[i];
        if (A[i] >= 0) res[i] = A[i] * Max; // 根据 A[i] 的正负性分别处理
        else res[i] = A[i] * Min;
    }
}

void Print(const char *name, int A[], int n) {
    cout << name << " = [";
    for (int i = 0; i < n; i++) {
        if (i) cout << ", ";
        cout << A[i];
    }
    cout << "]" << endl;
}

int main() {
    // 教材示例：A[]={1,4,-9,6}，得到 res[]={6,24,81,36}
    int A[] = {1, 4, -9, 6};
    int res[4];
    int n = 4;
    Print("A", A, n);
    calMulMax(A, res, n);
    Print("res", res, n);

    // 另一组数据：全为负数 A[]={-5,-2,-3}，应有 res[]={25,6,9}
    int B[] = {-5, -2, -3};
    int resB[3];
    n = 3;
    Print("A", B, n);
    calMulMax(B, resB, n);
    Print("res", resB, n);
    return 0;
}

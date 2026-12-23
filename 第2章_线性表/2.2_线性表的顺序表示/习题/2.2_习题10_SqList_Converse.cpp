// ============================================================
// 文件：2.2_习题10_SqList_Converse.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 10 题；答案见 2.2.4 答案与解析（P26-P27）
// 内容：一维数组 + 序列循环左移 Converse（基于 Reverse 三次逆置）
// 题目：【2010 统考真题】设将 n（n>1）个整数存放到一维数组 R 中。设计一个在时间和
//       空间两方面都尽可能高效的算法。将 R 中保存的序列循环左移 p（0<p<n）个位置，
//       即将 R 中的数据由 (X0,X1,…,Xn-1) 变换为 (Xp,Xp+1,…,Xn-1,X0,X1,…,Xp-1)。
// 算法思想：可将问题视为把数组 ab 转换成数组 ba（a 代表数组的前 p 个元素，b 代表数组
//           中余下的 n-p 个元素），先将 a 逆置得到 a^-1b，再将 b 逆置得到 a^-1b^-1，最后
//           将整个 a^-1b^-1 逆置得到 (a^-1b^-1)^-1 = ba。设 Reverse 函数执行将数组逆置
//           的操作，对 abcdefgh 向左循环移动 3（p=3）个位置的过程如下：
//           Reverse(0,p-1) 得到 cbadefgh；
//           Reverse(p,n-1) 得到 cbahgfed；
//           Reverse(0,n-1) 得到 defghabc。
//           注：在 Reverse 中，两个参数分别表示数组中待转换元素的始末位置。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

void Reverse(int R[], int from, int to) {
    int i, temp;
    for (i = 0; i < (to - from + 1) / 2; i++) {
        temp = R[from + i]; R[from + i] = R[to - i]; R[to - i] = temp;
    }
}

void Converse(int R[], int n, int p) {
    Reverse(R, 0, p - 1);
    Reverse(R, p, n - 1);
    Reverse(R, 0, n - 1);
}

void Print(int R[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i) cout << ", ";
        cout << R[i];
    }
    cout << "]" << endl;
}

int main() {
    int R[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int n = 8, p = 3;
    cout << "循环左移前：";
    Print(R, n);
    Converse(R, n, p);
    cout << "循环左移 " << p << " 个位置后：";
    Print(R, n);

    // 另一组数据：p=5
    int R2[] = {10, 20, 30, 40, 50, 60, 70, 80};
    cout << "循环左移前：";
    Print(R2, n);
    Converse(R2, n, 5);
    cout << "循环左移 5 个位置后：";
    Print(R2, n);
    return 0;
}

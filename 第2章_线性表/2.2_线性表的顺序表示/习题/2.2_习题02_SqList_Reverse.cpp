// ============================================================
// 文件：2.2_习题02_SqList_Reverse.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 02 题；答案见 2.2.4 答案与解析（P23）
// 内容：顺序表 + 逆置算法 Reverse
// 题目：设计一个高效算法，将顺序表 L 的所有元素逆置，要求算法的空间复杂度为 O(1)。
// 算法思想：扫描顺序表 L 的前半部分元素，对于元素 L.data[i]（0<=i<L.length/2），
//           将其与后半部分的对应元素 L.data[L.length-i-1] 进行交换。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

void Reverse(SqList &L) {
    ElemType temp;                      // 辅助变量
    for (int i = 0; i < L.length / 2; i++) {
        temp = L.data[i];               // 交换 L.data[i] 与 L.data[L.length-i-1]
        L.data[i] = L.data[L.length - i - 1];
        L.data[L.length - i - 1] = temp;
    }
}

void Print(const SqList &L) {
    cout << "[";
    for (int i = 0; i < L.length; i++) {
        if (i) cout << ", ";
        cout << L.data[i];
    }
    cout << "]（表长 " << L.length << "）" << endl;
}

int main() {
    SqList L;
    L.length = 0;
    int a[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++)
        L.data[L.length++] = a[i];

    cout << "逆置前：";
    Print(L);
    Reverse(L);
    cout << "逆置后：";
    Print(L);

    // 偶数个元素的顺序表
    SqList L2;
    L2.length = 0;
    int b[] = {10, 20, 30, 40};
    for (int i = 0; i < 4; i++)
        L2.data[L2.length++] = b[i];

    cout << "逆置前：";
    Print(L2);
    Reverse(L2);
    cout << "逆置后：";
    Print(L2);
    return 0;
}

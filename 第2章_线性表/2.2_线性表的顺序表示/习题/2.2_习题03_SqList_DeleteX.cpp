// ============================================================
// 文件：2.2_习题03_SqList_DeleteX.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 03 题；答案见 2.2.4 答案与解析（P23）
// 内容：顺序表 + 删除所有值为 x 的元素（解法1 del_x_1、解法2 del_x_2）
// 题目：对长度为 n 的顺序表 L，编写一个时间复杂度为 O(n)、空间复杂度为 O(1) 的算法，
//       该算法删除顺序表中所有值为 x 的数据元素。
// 算法思想：
//   解法1：用 k 记录顺序表 L 中不等于 x 的元素个数（需要保存的元素个数），扫描时将
//          不等于 x 的元素移动到下标 k 的位置，并更新 k 值。扫描结束后修改 L 的长度。
//   解法2：用 k 记录顺序表 L 中等于 x 的元素个数，一边扫描 L，一边统计 k，并将不等于
//          x 的元素前移 k 个位置。扫描结束后修改 L 的长度。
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

// 解法1：本算法实现删除顺序表 L 中所有值为 x 的数据元素
void del_x_1(SqList &L, ElemType x) {
    int k = 0, i;                       // 记录值不等于 x 的元素个数
    for (i = 0; i < L.length; i++)
        if (L.data[i] != x) {
            L.data[k] = L.data[i];
            k++;                        // 不等于 x 的元素增 1
        }
    L.length = k;                       // 顺序表 L 的长度等于 k
}

// 解法2
void del_x_2(SqList &L, ElemType x) {
    int k = 0, i = 0;                   // k 记录值等于 x 的元素个数
    while (i < L.length) {
        if (L.data[i] == x)
            k++;
        else
            L.data[i - k] = L.data[i];  // 当前元素前移 k 个位置
        i++;
    }
    L.length = L.length - k;            // 顺序表 L 的长度递减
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
    int init[] = {1, 2, 3, 2, 4, 2, 5};
    int n = 7;

    // 解法1
    SqList L1;
    L1.length = 0;
    for (int i = 0; i < n; i++)
        L1.data[L1.length++] = init[i];
    cout << "解法1 删除前：";
    Print(L1);
    del_x_1(L1, 2);
    cout << "解法1 删除 2 后：";
    Print(L1);

    // 解法2
    SqList L2;
    L2.length = 0;
    for (int i = 0; i < n; i++)
        L2.data[L2.length++] = init[i];
    cout << "解法2 删除前：";
    Print(L2);
    del_x_2(L2, 2);
    cout << "解法2 删除 2 后：";
    Print(L2);
    return 0;
}

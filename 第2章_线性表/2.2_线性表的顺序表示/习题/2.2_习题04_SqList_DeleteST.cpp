// ============================================================
// 文件：2.2_习题04_SqList_DeleteST.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 04 题；答案见 2.2.4 答案与解析（P24）
// 内容：顺序表 + 删除值在给定区间 [s, t] 内的所有元素 Del_s_t
// 题目：从顺序表中删除其值在给定值 s 和 t 之间（包含 s 和 t，要求 s<t）的所有元素，
//       若 s 或 t 不合理或顺序表为空，则显示出错信息并退出运行。
// 算法思想：从前向后扫描顺序表 L，用 k 记录值在 s 和 t 之间的元素个数（初始时 k=0）。
//           对于当前扫描的元素，若其值不在 s 和 t 之间，则前移 k 个位置；否则执行 k++。
//           每个不在 s 和 t 之间的元素仅移动一次，因此算法效率高。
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

// 删除顺序表 L 中值在给定值 s 和 t（要求 s<t）之间的所有元素
bool Del_s_t(SqList &L, ElemType s, ElemType t) {
    int i, k = 0;
    if (L.length == 0 || s >= t)
        return false;                   // 线性表为空或 s、t 不合法，返回
    for (i = 0; i < L.length; i++) {
        if (L.data[i] >= s && L.data[i] <= t)
            k++;
        else
            L.data[i - k] = L.data[i];  // 当前元素前移 k 个位置
    } // for
    L.length -= k;                      // 长度减小
    return true;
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
    int init[] = {1, 3, 5, 7, 9, 2, 4, 6};
    for (int i = 0; i < 8; i++)
        L.data[L.length++] = init[i];

    cout << "删除前：";
    Print(L);

    // 删除值在 [3, 6] 之间的元素
    if (Del_s_t(L, 3, 6)) {
        cout << "删除值在 [3, 6] 内的元素后：";
        Print(L);
    } else {
        cout << "出错：顺序表为空或 s、t 不合法" << endl;
    }

    // s、t 不合理（s >= t）
    cout << "s=8, t=3 时调用 Del_s_t："
         << (Del_s_t(L, 8, 3) ? "成功" : "失败（s、t 不合法）") << endl;

    // 空表
    SqList empty;
    empty.length = 0;
    cout << "对空表调用 Del_s_t："
         << (Del_s_t(empty, 1, 5) ? "成功" : "失败（表空）") << endl;
    return 0;
}

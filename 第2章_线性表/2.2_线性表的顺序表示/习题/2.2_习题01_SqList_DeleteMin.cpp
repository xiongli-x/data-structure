// ============================================================
// 文件：2.2_习题01_SqList_DeleteMin.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 01 题；答案见 2.2.4 答案与解析（P22-P23）
// 题目：从顺序表中删除具有最小值的元素（假设唯一）并由函数返回被删元素的值。
//       空出的位置由最后一个元素填补，若顺序表为空则显示出错信息并退出运行。
// 算法思想：搜索整个顺序表，查找最小值元素并记住其位置，搜索结束后用最后一个
//           元素填补空出的原最小值元素的位置。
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

// 教材代码：删除顺序表 L 中最小值元素结点，并通过引用型参数 value 返回其值
// 若删除成功，则返回 true；否则返回 false
bool Del_Min(SqList &L, ElemType &value) {
    if (L.length == 0)
        return false;                       // 表空，中止操作返回
    value = L.data[0];
    int pos = 0;                            // 假定 0 号元素的值最小
    for (int i = 1; i < L.length; i++)      // 循环，寻找具有最小值的元素
        if (L.data[i] < value) {            // 让 value 记忆当前具有最小值的元素
            value = L.data[i];
            pos = i;
        }
    L.data[pos] = L.data[L.length - 1];     // 空出的位置由最后一个元素填补
    L.length--;                             // 此时，value 为最小值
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
    ElemType init[] = {5, 2, 9, 1, 7};
    for (int i = 0; i < 5; i++)
        L.data[L.length++] = init[i];

    cout << "原顺序表：";
    Print(L);

    ElemType minVal;
    if (Del_Min(L, minVal)) {
        cout << "被删除的最小值为：" << minVal << endl;
        cout << "删除后顺序表：";
        Print(L);                           // 最后一个元素 7 填补到原最小值 1 的位置
    }

    // 空表的边界情况
    SqList empty;
    empty.length = 0;
    ElemType v;
    cout << "对空表执行 Del_Min："
         << (Del_Min(empty, v) ? "成功" : "失败（表空）") << endl;
    return 0;
}

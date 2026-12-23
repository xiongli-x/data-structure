// ============================================================
// 文件：2.2_习题05_SeqList_DeleteSame.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.3 本节试题精选
//      二、综合应用题 第 05 题；答案见 2.2.4 答案与解析（P24）
// 内容：有序顺序表 + 删除所有值重复的元素 Delete_Same
// 题目：从有序顺序表中删除所有其值重复的元素，使表中所有元素的值均不同。
// 算法思想：注意是有序顺序表，值相同的元素一定在连续的位置上，用类似于直接插入排序的
//           思想，初始时将第一个元素视为非重复的有序表。之后依次判断后面的元素是否与
//           前面非重复有序表的最后一个元素相同，若相同，则继续向后判断，若不同，则插入
//           前面的非重复有序表的最后，直至判断到表尾为止。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

// 教材函数参数用的是 SeqList，这里按教材命名该类型
typedef struct {
    ElemType data[MaxSize];
    int length;
} SeqList;

bool Delete_Same(SeqList& L) {
    if (L.length == 0)
        return false;
    int i, j;                           // i 存储第一个不相同的元素，j 为工作指针
    for (i = 0, j = 1; j < L.length; j++)
        if (L.data[i] != L.data[j])     // 查找下一个与上一个元素值不同的元素
            L.data[++i] = L.data[j];    // 找到后，将元素前移
    L.length = i + 1;
    return true;
}

void Print(const SeqList &L) {
    cout << "[";
    for (int i = 0; i < L.length; i++) {
        if (i) cout << ", ";
        cout << L.data[i];
    }
    cout << "]（表长 " << L.length << "）" << endl;
}

int main() {
    SeqList L;
    L.length = 0;
    // 教材思考题中的序列 1,2,2,2,2,3,3,3,4,4,5
    int init[] = {1, 2, 2, 2, 2, 3, 3, 3, 4, 4, 5};
    for (int i = 0; i < 11; i++)
        L.data[L.length++] = init[i];

    cout << "删除前：";
    Print(L);
    if (Delete_Same(L)) {
        cout << "删除重复元素后：";
        Print(L);
    }

    SeqList empty;
    empty.length = 0;
    cout << "对空表执行 Delete_Same："
         << (Delete_Same(empty) ? "成功" : "失败（表空）") << endl;
    return 0;
}

// ============================================================
// 文件：2.2.2_SqList_InitList.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.2 顺序表上基本操作的实现（P16）
// 内容：顺序表（静态分配）的初始化 InitList
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50

typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

// 静态分配：在声明顺序表时，数组空间已由编译器分配
void InitList(SqList &L) {          // 声明一个顺序表
    L.length = 0;                   // 顺序表初始长度为 0
}

int main() {
    SqList L;                       // 声明一个顺序表
    InitList(L);                    // 初始化顺序表

    cout << "初始化后表长 length = " << L.length << endl;
    cout << "数组容量 MaxSize = " << MaxSize << endl;
    return 0;
}

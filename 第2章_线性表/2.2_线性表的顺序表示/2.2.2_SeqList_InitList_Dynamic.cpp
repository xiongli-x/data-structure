// ============================================================
// 文件：2.2.2_SeqList_InitList_Dynamic.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.2 顺序表上基本操作的实现（P16）
// 内容：顺序表（动态分配）的初始化 InitList
// 说明：需在运行时为顺序表分配初始大小的数组空间，并设置长度和容量
// ============================================================
#include <iostream>
#include <cstdlib>
using namespace std;

typedef int ElemType;

#define InitSize 100

typedef struct {
    ElemType *data;
    int MaxSize, length;
} SeqList;

void InitList(SeqList &L) {
    L.data = (ElemType *)malloc(sizeof(ElemType) * InitSize);   // 分配存储空间
    L.length = 0;                   // 顺序表初始长度为 0
    L.MaxSize = InitSize;           // 初始存储容量
}

int main() {
    SeqList L;
    InitList(L);

    cout << "初始化后表长 length = " << L.length << endl;
    cout << "初始存储容量 MaxSize = " << L.MaxSize << endl;
    cout << "存储空间地址 data = " << L.data << endl;

    free(L.data);
    return 0;
}

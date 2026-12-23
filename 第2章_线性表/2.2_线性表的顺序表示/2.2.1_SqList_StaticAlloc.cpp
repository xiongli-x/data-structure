// ============================================================
// 文件：2.2.1_SqList_StaticAlloc.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.2.1 顺序表的定义（P15）
// 内容：顺序表的静态分配存储结构定义
// 说明：数组大小和存储空间在编译时已固定，空间占满后再插入会导致溢出
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50                  // 定义线性表的最大长度

typedef struct {
    ElemType data[MaxSize];         // 顺序表的元素
    int length;                     // 顺序表的当前长度
} SqList;                           // 顺序表的类型定义

int main() {
    SqList L;                       // 声明一个顺序表
    L.length = 0;                   // 初始长度为 0

    for (int i = 0; i < 5; i++)     // 依次存放 10, 20, 30, 40, 50
        L.data[L.length++] = (i + 1) * 10;

    cout << "静态分配顺序表的最大容量 MaxSize = " << MaxSize << endl;
    cout << "当前表长 length = " << L.length << endl;
    cout << "表中元素：";
    for (int i = 0; i < L.length; i++)
        cout << L.data[i] << " ";
    cout << endl;
    return 0;
}

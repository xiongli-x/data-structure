// ============================================================
// 文件：2.3.5_SLinkList_StaticListDefine.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.5 静态链表（P38）
// 内容：静态链表的结构类型定义 SLinkList（数组模拟链式存储结构）
// 说明：静态链表用数组来模拟线性表的链式存储结构。每个结点包含两个域：data 域和 next 域；
//       这里的指针实际上是结点在数组中的相对地址（数组下标），也称游标。
//       静态链表以 next==-1 作为其结束标志。
// 时间复杂度：—   空间复杂度：O(MaxSize)
// 注：教材用 ElemType 泛指元素类型；图 2.14 的示例数据为字符 a,b,c,d，这里取 ElemType 为 char。
// ============================================================
#include <iostream>
using namespace std;

typedef char ElemType;   // 图 2.14 示例中数据域存字符 a,b,c,d

#define MaxSize 50       //静态链表的最大长度
typedef struct{          //静态链表的结构类型定义
    ElemType data;       //存储数据元素
    int next;            //下一个元素的数组下标
} SLinkList[MaxSize];

int main() {
    // 按教材图 2.14(a) 构造静态链表：a[0] 为头结点，a[3] 为表尾结点（next = -1）
    SLinkList a;
    for (int i = 0; i < MaxSize; i++) {
        a[i].data = 0;
        a[i].next = -1;
    }
    a[0].next = 2;                     // 头结点 a[0] -> 下标 2
    a[1].data = 'b'; a[1].next = 6;
    a[2].data = 'a'; a[2].next = 1;
    a[3].data = 'd'; a[3].next = -1;   // 表尾：next == -1 表示结束
    a[6].data = 'c'; a[6].next = 3;

    cout << "静态链表（从头结点 a[0] 沿 next 遍历）：";
    for (int i = a[0].next; i != -1; i = a[i].next)
        cout << "a[" << i << "]=" << a[i].data << " ";
    cout << endl;

    cout << "遍历顺序：" << "a[0] -> a[2] -> a[1] -> a[6] -> a[3]，a[3].next = -1 结束" << endl;
    return 0;
}

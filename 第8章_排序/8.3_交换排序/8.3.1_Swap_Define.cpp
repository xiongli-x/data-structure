// ============================================================
// 文件：8.3.1_Swap_Define.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.3.1 冒泡排序（P340 脚注①）
// 内容：两两交换元素的函数 swap(int &a, int &b)
// 说明：教材 P340 脚注① 原文：“本章有多处要两两交换元素，为使代码更简洁，使用函数
//       swap(int &a, int &b)，其定义如下：int temp=a; a=b; b=temp;”
// 时间复杂度：O(1)   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

void swap(ElemType &a, ElemType &b) {   //交换两个元素
    ElemType temp = a; a = b; b = temp;
}

int main() {
    ElemType x = 49, y = 38;
    cout << "交换前：x = " << x << "，y = " << y << endl;

    swap(x, y);                          //使用教材封装的 swap 函数交换

    cout << "交换后：x = " << x << "，y = " << y << endl;
    return 0;
}

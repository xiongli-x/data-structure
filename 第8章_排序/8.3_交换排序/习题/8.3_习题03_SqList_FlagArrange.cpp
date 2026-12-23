// ============================================================
// 文件：8.3_习题03_SqList_FlagArrange.cpp
// 来源：王道《2027年数据结构考研复习指导》第8章 8.3.3 本节试题精选
//       二、综合应用题 第 03 题；答案见 8.3.4 答案与解析（P349-P350）
// 题目：荷兰国旗问题：设有一个仅由红、白、蓝三种颜色的条块组成的条块序列，存储
//       在一个顺序表中，请编写一个时间复杂度为 O(n) 的算法，使得这些条块按红、白、
//       蓝的顺序排好，即排成荷兰国旗图案，请完成算法实现：
//       typedef enum{RED, WHITE, BLUE} color;      //设置枚举数组
//       void Flag_Arrange(color a[], int n) { ... }
// 算法思想：顺序扫描线性表，将红色条块交换到线性表的最前面，蓝色条块交换到线性表
//           的最后面。为此，设立三个指针，其中，j 为工作指针，表示当前扫描的元素，
//           i 以前的元素全部为红色，k 以后的元素全部为蓝色。根据 j 所指示元素的颜色，
//           决定将其交换到序列的前部或尾部。初始时 i=0，j=0，k=n-1。
// 时间复杂度：O(n)    空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef enum{RED,WHITE,BLUE} color;  //设置枚举数组

// 教材脚注① 给出的两两交换函数（教材习题代码中写作 Swap）
void Swap(color &a, color &b) {
    color temp = a; a = b; b = temp;
}

void Flag_Arrange(color a[],int n){
    int i=0,j=0,k=n-1;
    while(j<=k)
        switch(a[j]){//判断条块的颜色
            case RED: Swap(a[i],a[j]);i++;j++;break;
                      //红色，则和 i 交换
            case WHITE: j++;break;
            case BLUE: Swap(a[j],a[k]);k--;
                      //蓝色，则和 k 交换
                      //这里没有 j++语句，以防止交换后 a[j] 仍为蓝色
        }
}

const char* Name(color c) {
    switch (c) {
        case RED:   return "红";
        case WHITE: return "白";
        default:    return "蓝";
    }
}

void Print(const color a[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << " ";
        cout << Name(a[i]);
    }
    cout << "]" << endl;
}

int main() {
    color a[] = {BLUE, WHITE, RED, BLUE, RED, WHITE, RED, WHITE, BLUE};
    int n = 9;

    cout << "初始条块序列：";
    Print(a, n);

    Flag_Arrange(a, n);

    cout << "排好后的序列（红、白、蓝）：";
    Print(a, n);
    return 0;
}

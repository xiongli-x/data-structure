// ============================================================
// 文件：3.1_习题05_SharedStack_PushPop.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.4 本节试题精选
//       二、综合应用题 第 05 题；答案见 3.1.5 答案与解析（P75-P76）
// 题目：设有两个栈 S1、S2 都采用顺序栈方式，并共享一个存储区 [0,...,maxsize-1]，为了
//       尽量利用空间，减少溢出的可能，可采用栈顶相向、迎面增长的存储方式。试设计
//       S1、S2 有关入栈和出栈的操作算法。
// 算法思想：两个栈共享向量空间，将两个栈的栈底设在向量两端，初始时，S1 栈顶指针为 -1，
//           S2 栈顶指针为 maxsize。两个栈顶指针相邻时为栈满。两个栈顶相向、迎面增长，
//           栈顶指针指向栈顶元素。S1 入栈时 top[0] 先加 1 再赋值，S2 入栈时 top[1] 先
//           减 1 再赋值；出栈顺序相反。
// 时间复杂度：O(1)   空间复杂度：O(1)（共享存储区由全局变量提供）
// 注：教材 P75 代码仅给出全局变量 “stk s;”，未给出初始化语句；按正文说明
//     “初始时，S1 栈顶指针为 -1，S2 栈顶指针为 maxsize”，在 main 开头完成初始化。
// ============================================================
#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;

#define maxsize 100                     //两个栈共享顺序存储空间所能达到的最多元素数，初始化为100
#define elemtp int                      //假设元素类型为整型
typedef struct {
    elemtp stack[maxsize];              //栈空间
    int top[2];                         //top为两个栈顶指针
} stk;
stk s;                                  //s是如上定义的结构类型变量，为全局变量

// 教材代码：入栈操作。i 为栈号，i=0 表示左边的 S1 栈，i=1 表示右边的 S2 栈，x 是入栈元素
// 入栈成功返回 1，否则返回 0
int Push(int i, elemtp x) {
    if (i < 0 || i > 1) {
        printf("栈号输入不对");
        exit(0);
    }
    if (s.top[1] - s.top[0] == 1) {
        printf("栈已满\n");
        return 0;
    }
    switch (i) {
        case 0: s.stack[++s.top[0]] = x; return 1; break;
        case 1: s.stack[--s.top[1]] = x; return 1;
    }
}

// 教材代码：出栈算法。i 代表栈号，i=0 时为 S1 栈，i=1 时为 S2 栈
// 出栈成功返回出栈元素，否则返回 -1
elemtp Pop(int i) {
    if (i < 0 || i > 1) {
        printf("栈号输入错误\n");
        exit(0);
    }
    switch (i) {
        case 0:
            if (s.top[0] == -1) {
                printf("栈空\n");
                return -1;
            }
            else
                return s.stack[s.top[0]--];
            break;
        case 1:
            if (s.top[1] == maxsize) {
                printf("栈空\n");
                return -1;
            }
            else
                return s.stack[s.top[1]++];
            break;
    }//switch
}

// 辅助函数：打印当前共享栈状态
void PrintStacks() {
    cout << "  S1（栈底->栈顶）：";
    for (int i = 0; i <= s.top[0]; i++) cout << s.stack[i] << " ";
    cout << " | top[0] = " << s.top[0] << endl;
    cout << "  S2（栈底->栈顶）：";
    for (int i = maxsize - 1; i >= s.top[1]; i--) cout << s.stack[i] << " ";
    cout << " | top[1] = " << s.top[1] << endl;
}

int main() {
    // 按教材正文初始化：S1 栈顶指针为 -1，S2 栈顶指针为 maxsize
    s.top[0] = -1;
    s.top[1] = maxsize;

    cout << "初始状态 top[0] = " << s.top[0] << "，top[1] = " << s.top[1] << endl;

    // S1 入栈 10、20、30
    cout << "S1 入栈 10 20 30：" << Push(0, 10) << Push(0, 20) << Push(0, 30) << endl;
    // S2 入栈 100、200
    cout << "S2 入栈 100 200：" << Push(1, 100) << Push(1, 200) << endl;
    PrintStacks();

    // 出栈时两栈顶指针相向移动
    cout << "S1 出栈：Pop(0) = " << Pop(0) << "，S1 出栈：Pop(0) = " << Pop(0) << endl;
    cout << "S2 出栈：Pop(1) = " << Pop(1) << endl;
    PrintStacks();

    // 出空剩余元素后再出栈应提示栈空并返回 -1
    cout << "Pop(0) = " << Pop(0) << "，Pop(1) = " << Pop(1) << endl;
    cout << "空栈继续出栈：Pop(0) = " << Pop(0) << "，Pop(1) = " << Pop(1) << endl;

    // 栈满测试：两栈合计共可入栈 maxsize 个元素（各入 50 个）
    for (int k = 0; k < maxsize / 2; k++) {
        Push(0, k);
        Push(1, k);
    }
    cout << "两栈共入栈 " << maxsize << " 个元素后：top[0] = " << s.top[0]
         << "，top[1] = " << s.top[1] << "（top[1]-top[0] == 1 表示栈满）" << endl;
    cout << "满栈时再 Push(1, 999) 返回值：" << Push(1, 999) << endl;
    return 0;
}

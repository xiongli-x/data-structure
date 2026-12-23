// ============================================================
// 文件：3.1.2_SqStack_Pop.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.1.2 栈的顺序存储结构（P65）
//       2. 顺序栈的基本操作 (4) 出栈
// 内容：顺序栈的出栈操作 Pop
// 说明：栈空（S.top == -1）时报错返回 false；否则先取出栈顶元素赋给 x，
//       再将栈顶指针减 1（原栈顶单元的残留数据不再属于栈内元素），返回 true。
// 时间复杂度：O(1)   空间复杂度：O(1)
// ============================================================
#include <iostream>
using namespace std;

typedef int ElemType;

#define MaxSize 50                  //定义栈中元素的最大个数
typedef struct {
    ElemType data[MaxSize];         //存放栈中元素
    int top;                        //栈顶指针
} SqStack;

bool Pop(SqStack &S, ElemType &x) {
    if (S.top == -1)                //栈空，报错
        return false;
    x = S.data[S.top--];            //先出栈，指针再减 1
    return true;
}

int main() {
    SqStack S;
    S.top = -1;
    ElemType init[] = {10, 20, 30};
    for (int i = 0; i < 3; i++)
        S.data[++S.top] = init[i];  //先压入 10 20 30，栈顶为 30

    ElemType x;
    while (Pop(S, x)) {
        cout << "出栈元素：" << x << "，剩余 top = " << S.top << endl;
    }

    // 此时栈已空，再出栈应报错
    cout << "空栈再 Pop：" << (Pop(S, x) ? "成功" : "失败（栈空）") << endl;
    return 0;
}

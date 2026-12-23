// ============================================================
// 文件：3.3_习题01_SeqStack_BracketsCheck.cpp
// 来源：王道《2027年数据结构考研复习指导》第3章 3.3.6 本节试题精选
//       二、综合应用题 第 01 题；答案见 3.3.7 答案与解析（P100）
// 题目：假设一个算术表达式中包含圆括号、方括号和花括号 3 种类型的括号，编写一个算法
//       来判别表达式中的括号是否配对，以字符 '\0' 作为算术表达式的结束符。
// 算法思想：扫描每个字符，遇到花、方、圆的左括号时入栈；遇到花、方、圆的右括号时
//           检查栈顶元素是否为相应的左括号，若是则出栈，否则配对错误；最后栈若不为空
//           也为错误。
// 时间复杂度：O(n)    空间复杂度：O(n)（栈最大深度为未匹配左括号的个数）
// 注：教材 P100 代码片段未声明栈 S 和栈顶元素变量 e，这里补全为 SqStack S; char e = 0;
//     （e 置初值，保证栈空时 Pop 失败也能判为不匹配）；并补全顺序栈的基本操作。
// ============================================================
#include <iostream>
#include <cstdio>
using namespace std;

typedef char ElemType;

#define MaxSize 50                  //定义栈中元素的最大个数
typedef struct {
    ElemType data[MaxSize];         //存放栈中元素
    int top;                        //栈顶指针
} SqStack;

void InitStack(SqStack &S) {
    S.top = -1;                     //初始化栈顶指针
}

bool Push(SqStack &S, ElemType x) {
    if (S.top == MaxSize - 1)       //栈满，报错
        return false;
    S.data[++S.top] = x;            //指针先加 1，再入栈
    return true;
}

bool Pop(SqStack &S, ElemType &x) {
    if (S.top == -1)                //栈空，报错
        return false;
    x = S.data[S.top--];            //先出栈，指针再减 1
    return true;
}

bool StackEmpty(SqStack S) {
    if (S.top == -1)                //栈空
        return true;
    else                            //不空
        return false;
}

// 教材代码：判别表达式 str 中的圆、方、花括号是否配对
bool BracketsCheck(char *str) {
    SqStack S;                      //栈，用于暂存遇到的左括号
    char e = 0;                     //出栈元素
    InitStack(S);                   //初始化栈
    int i = 0;
    while (str[i] != '\0') {
        switch (str[i]) {
            //左括号入栈
            case '(': Push(S, '('); break;
            case '[': Push(S, '['); break;
            case '{': Push(S, '{'); break;
            //遇到右括号，检测栈顶
            case ')': Pop(S, e);
                if (e != '(') return false;
                break;
            case ']': Pop(S, e);
                if (e != '[') return false;
                break;
            case '}': Pop(S, e);
                if (e != '{') return false;
                break;
            default:
                break;
        } //switch
        i++;
    } //while
    if (!StackEmpty(S)) {
        printf("括号不匹配\n");
        return false;
    }
    else {
        printf("括号匹配\n");
        return true;
    }
}

int main() {
    // 测试用例（含三种括号、嵌套、错配、多余右括号、未闭合左括号及普通字符）
    char t1[] = "{[()]}";                 // 匹配
    char t2[] = "([)]";                   // 错配：栈顶 ( 与 ] 不配对
    char t3[] = "(((";                    // 左括号未闭合
    char t4[] = "(]";                     // 错配
    char t5[] = ")";                      // 多余右括号
    char t6[] = "a+(b*[c-{d+e}])/f";      // 匹配
    char t7[] = "{[}]";                   // 错配：栈顶 [ 与 } 不配对
    char *tests[] = {t1, t2, t3, t4, t5, t6, t7};

    for (int k = 0; k < 7; k++) {
        cout << "表达式 " << tests[k] << " -> ";
        cout.flush();
        bool ok = BracketsCheck(tests[k]);
        cout << "BracketsCheck 返回 " << (ok ? "true" : "false") << endl;
    }
    return 0;
}

// ============================================================
// 文件：4.2.3_KMP_GetNextval.cpp
// 来源：王道《2027年数据结构考研复习指导》第4章 4.2.3 KMP 算法的进一步优化（P117）
// 内容：求修正后的 nextval 数组的算法 get_nextval
// 说明：问题根源在于：不应出现 p_j = p_(next[j])。因为 p_j ≠ S_i 时，下一轮将用
//       p_(next[j]) 与 S_i 比较；若 p_(next[j]) = p_j，则相当于用与 p_j 相同的
//       字符去匹配已知不等的 S_i，结果必定仍是失配。因此当出现 p_j = p_(next[j])
//       时，应不断将 next[j] 替换为 next[next[j]]，直到找到某个位置 k，使得
//       p_j ≠ p_k 或 k=0 为止，修正后的新数组称为 nextval 数组。
//       计算 nextval 数组的算法如下（匹配算法不变）。
// 时间复杂度：O(m)（m 为模式串长）   空间复杂度：O(m)（nextval 数组）
// ============================================================
#include <iostream>
using namespace std;

#define MAXLEN 255                  // 预定义最大串长为 255
typedef struct {
    char ch[MAXLEN];                // 每个分量存储一个字符
    int length;                     // 串的实际长度
} SString;

// 教材代码（P117）：求模式串 T 的 nextval 数组
void get_nextval(SString T, int nextval[]) {
    int i = 1, j = 0;
    nextval[1] = 0;
    while (i < T.length) {
        if (j == 0 || T.ch[i] == T.ch[j]) {
            ++i; ++j;
            if (T.ch[i] != T.ch[j])  nextval[i] = j;
            else  nextval[i] = nextval[j];
        }
        else
            j = nextval[j];
    }
}

// 辅助函数：由字符串字面量构造 SString（字符存入 ch[1..length]，从下标 1 开始）
void StrAssign(SString &S, const char *chars) {
    int i = 0;
    while (chars[i] != '\0' && i + 1 < MAXLEN) {
        S.ch[i + 1] = chars[i];
        i++;
    }
    S.length = i;
}

// 辅助函数：按编号 1..length 输出 nextval 数组
void PrintNextval(const SString &T, const int nextval[]) {
    cout << "模式串 T = ";
    for (int i = 1; i <= T.length; i++) cout << T.ch[i];
    cout << "，nextval[1.." << T.length << "] = ";
    for (int i = 1; i <= T.length; i++) {
        if (i > 1) cout << " ";
        cout << nextval[i];
    }
    cout << endl;
}

int main() {
    int nextval[MAXLEN + 1];

    SString T1;
    StrAssign(T1, "aaaab");         // 图 4.5 的示例模式串
    get_nextval(T1, nextval);
    PrintNextval(T1, nextval);      // 期望：0 0 0 0 4

    SString T2;
    StrAssign(T2, "abcac");
    get_nextval(T2, nextval);
    PrintNextval(T2, nextval);      // 期望：0 1 1 0 2

    SString T3;
    StrAssign(T3, "ababaa");
    get_nextval(T3, nextval);
    PrintNextval(T3, nextval);      // 期望：0 1 0 1 0 4
    return 0;
}

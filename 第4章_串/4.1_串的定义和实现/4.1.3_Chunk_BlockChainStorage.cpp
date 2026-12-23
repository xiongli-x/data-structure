// ============================================================
// 文件：4.1.3_Chunk_BlockChainStorage.cpp
// 来源：王道《2027年数据结构考研复习指导》第4章 4.1.3 串的存储结构
//       3. 块链存储表示（P111，图 4.1）
// 内容：串的块链存储结构示意（每个结点存放 4 个字符，块大小为 4）
// 说明：类似于线性表的链式存储结构，串也可采用链表形式存储。考虑到串的特殊性
//       （每个元素仅为单个字符），实际实现中，每个链表结点可存放一个或多个字符。
//       每个结点称为一个块，整个链表称为块链结构。图 4.1(a) 显示了块大小为 4
//       的链表（每个结点存放 4 个字符），最后一块占不满时通常用“#”补齐。
//       如串 "ABCDEFGHI" 被划分为 "ABCD" -> "EFGH" -> "I###" 三个块。
// 注：教材本段只有文字说明与图 4.1（未给出代码框），本文件按图 4.1(a) 的块大小
//     为 4 的链表整理成可运行的类型定义与构造示例。
// 时间复杂度：O(n)（构造）   空间复杂度：O(n)
// ============================================================
#include <iostream>
using namespace std;

#define ChunkSize 4                 // 块大小：每个结点存放 4 个字符（图 4.1(a)）

typedef struct Chunk {
    char ch[ChunkSize];             // 每个结点（块）存放 ChunkSize 个字符
    struct Chunk *next;
} Chunk;

typedef struct {
    Chunk *head, *tail;             // 串的头指针和尾指针
    int length;                     // 串的当前长度
} LString;

// 辅助函数：按图 4.1(a) 的方式把字符串划分为若干块，最后一块用 '#' 补齐
void Build_LString(LString &S, const char *chars) {
    S.head = S.tail = NULL;
    S.length = 0;
    int n = 0;
    while (chars[n] != '\0') n++;
    S.length = n;

    for (int pos = 0; pos < n; pos += ChunkSize) {
        Chunk *p = new Chunk;
        for (int k = 0; k < ChunkSize; k++)
            p->ch[k] = (pos + k < n) ? chars[pos + k] : '#';   // 占不满用“#”补齐
        p->next = NULL;
        if (S.head == NULL)
            S.head = S.tail = p;
        else {
            S.tail->next = p;
            S.tail = p;
        }
    }
}

// 辅助函数：输出块链串（原串字符加 '#' 补齐位）
void Print_LString(const LString &S) {
    for (Chunk *p = S.head; p != NULL; p = p->next) {
        cout << "[";
        for (int k = 0; k < ChunkSize; k++)
            cout << p->ch[k];
        cout << "]";
        if (p->next != NULL) cout << " -> ";
    }
    cout << "（串长 " << S.length << "）" << endl;
}

// 辅助函数：释放块链
void Destroy_LString(LString &S) {
    Chunk *p = S.head;
    while (p != NULL) {
        Chunk *q = p->next;
        delete p;
        p = q;
    }
    S.head = S.tail = NULL;
    S.length = 0;
}

int main() {
    LString S;
    Build_LString(S, "ABCDEFGHI");  // 图 4.1(a)：ABCD | EFGH | I###
    cout << "块大小为 " << ChunkSize << " 的块链串 \"ABCDEFGHI\"：" << endl;
    Print_LString(S);
    Destroy_LString(S);
    return 0;
}

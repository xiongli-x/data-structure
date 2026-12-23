// ============================================================
// 文件：2.3.2_LinkList_HeadInsert.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P35）
// 内容：采用头插法建立单链表 List_HeadInsert
// 说明：从一个空表开始，生成新结点 *s，并将读取的数据存入其数据域。然后令 s->next
//       指向头结点当前 next 所指的结点，再将头结点的 next 指向 *s。重复此过程，
//       新结点始终成为第一个数据结点，最终链表中元素顺序与输入顺序相反（逆向建立单链表）。
// 时间复杂度：O(n)（每插入一个结点的时间复杂度为 O(1)，总时间复杂度为 O(n)）；空间复杂度：O(n)
// 注：教材函数体内用 scanf 读数据（输入 9999 表示结束）；main 中把测试数据写入临时文件
//     并用 freopen 重定向到 stdin，保证程序无需键盘输入即可自动运行。
// ============================================================
#include <iostream>
#include <cstdlib>
#include <cstdio>
using namespace std;

typedef int ElemType;

typedef struct LNode{          //定义单链表结点类型
    ElemType data;             //数据域
    struct LNode *next;        //指针域
}LNode, *LinkList;

LinkList List_HeadInsert(LinkList &L){  //逆向建立单链表
    LNode *s; int x;                    //设元素类型为整型
    L=(LNode*)malloc(sizeof(LNode));    //创建头结点
    L->next=NULL;                       //初始为空链表
    scanf("%d",&x);                     //输入结点的值
    while(x!=9999){                     //输入 9999 表示结束
        s=(LNode*)malloc(sizeof(LNode));//创建新结点
        s->data=x;
        s->next=L->next;
        L->next=s;                      //将新结点插入表中，L 为头指针
        scanf("%d",&x);
    }
    return L;
}

int main() {
    // 把测试数据写入临时文件，再重定向为标准输入（相当于键盘依次输入 10 20 30 40 50 9999）
    const char *inFile = "_tmp_2_3_2_HeadInsert_in.txt";
    FILE *fp = fopen(inFile, "w");
    if (fp == NULL) {
        cout << "创建临时输入文件失败" << endl;
        return 1;
    }
    fprintf(fp, "10 20 30 40 50 9999\n");
    fclose(fp);
    if (freopen(inFile, "r", stdin) == NULL) {
        cout << "重定向标准输入失败" << endl;
        return 1;
    }

    cout << "输入序列：10 20 30 40 50（9999 结束）" << endl;
    LinkList L = NULL;
    L = List_HeadInsert(L);

    FILE *back = freopen("CON", "r", stdin);   // 恢复标准输入，便于删除临时文件
    (void)back;
    remove(inFile);

    cout << "头插法建立的单链表（与输入顺序相反）：";
    for (LNode *p = L->next; p != NULL; p = p->next)
        cout << p->data << " ";
    cout << endl;

    while (L != NULL) {
        LNode *t = L;
        L = L->next;
        free(t);
    }
    return 0;
}

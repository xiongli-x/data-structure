// ============================================================
// 文件：2.3.2_LinkList_TailInsert.cpp
// 来源：王道《2027年数据结构考研复习指导》第2章 2.3.2 单链表上基本操作的实现（P35）
// 内容：采用尾插法建立单链表 List_TailInsert
// 说明：若希望输入顺序与链表中元素顺序一致，可采用尾插法。维护一个尾指针 r，
//       始终指向当前表的尾结点：令 r->next 指向新结点 *s，再将 r 更新为 s，
//       使其继续指向新的尾结点；最后将尾结点的 next 置空。
// 时间复杂度：O(n)（附设尾指针，无须遍历查找尾部）；空间复杂度：O(n)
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

LinkList List_TailInsert(LinkList &L){  //正向建立单链表
    int x;                              //设元素类型为整型
    L=(LNode*)malloc(sizeof(LNode));    //创建头结点
    LNode *s,*r=L;                      //r 为表尾指针
    scanf("%d",&x);                     //输入结点的值
    while(x!=9999){                     //输入 9999 表示结束
        s=(LNode *)malloc(sizeof(LNode));
        s->data=x;
        r->next=s;
        r=s;                            //r 指向新的表尾结点
        scanf("%d",&x);
    }
    r->next=NULL;                       //尾结点指针置空
    return L;
}

int main() {
    // 把测试数据写入临时文件，再重定向为标准输入（相当于键盘依次输入 10 20 30 40 50 9999）
    const char *inFile = "_tmp_2_3_2_TailInsert_in.txt";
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
    L = List_TailInsert(L);

    FILE *back = freopen("CON", "r", stdin);   // 恢复标准输入，便于删除临时文件
    (void)back;
    remove(inFile);

    cout << "尾插法建立的单链表（与输入顺序一致）：";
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

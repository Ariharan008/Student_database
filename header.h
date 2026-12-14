#include<stdio.h>
typedef struct stu{
        int id;
        char name[100];
        float mark;
        struct stu *next;
}sll;
void add_begin(sll **);
void add_middle(sll **);
void add_end(sll **);
void print(sll *);
int count(sll *);
void read(sll **);
void save(sll *);
void sort(sll *);
void search(sll *);
void del(sll **);
void lar(sll *);
int autoid(sll *);
void sort1(sll *);
void update(sll *);

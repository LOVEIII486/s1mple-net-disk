#ifndef __PATH_STACK_H
#define __PATH_STACK_H

#include <stdbool.h>

typedef char *ElementType;

// 栈的基本单元-栈帧的结点类型定义
typedef struct node
{
    ElementType data;
    struct node *next;
} StackFrame;

typedef struct
{
    StackFrame *top; // 栈顶指针
} Stack;

Stack *stack_create();
void stack_destroy(Stack *s);
bool is_empty(Stack *s);
void stack_push(Stack *s, ElementType data);
ElementType stack_pop(Stack *s);

#endif /* __PATH_STACK_H */

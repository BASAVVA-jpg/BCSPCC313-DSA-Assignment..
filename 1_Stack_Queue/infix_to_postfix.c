**Problem Statement: Infix to Postfix Conversion Using Stack**
Write a C program to convert a given infix expression into its equivalent postfix expression using a stack. The program should use operator precedence and associativity rules to arrange the operators correctly and display the resulting postfix expression.

  
CODE:
  
#include <stdio.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char ch)
{
    stack[++top] = ch;
}

char pop()
{
    return stack[top--];
}

int precedence(char ch)
{
    if (ch == '^')
        return 3;
    else if (ch == '*' || ch == '/')
        return 2;
    else if (ch == '+' || ch == '-')
        return 1;

    return 0;
}

void infixToPostfix(char infix[])
{
    char postfix[MAX];
    int i, j = 0;
    char ch;

    for (i = 0; infix[i] != '\0'; i++)
    {
        ch = infix[i];

        if (isalnum(ch))
        {
            postfix[j++] = ch;
        }
        else if (ch == '(')
        {
            push(ch);
        }
        else if (ch == ')')
        {
            while (top != -1 && stack[top] != '(')
                postfix[j++] = pop();

            if (top != -1)
                pop();
        }
        else
        {
            while (top != -1 && stack[top] != '(' &&
                  (precedence(stack[top]) > precedence(ch) ||
                  (precedence(stack[top]) == precedence(ch) && ch != '^')))
            {
                postfix[j++] = pop();
            }

            push(ch);
        }
    }

    while (top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';

    printf("Postfix Expression: %s\n", postfix);
}

int main()
{
    char infix[MAX];

    printf("Enter Infix Expression: ");
    scanf("%99s", infix);

    infixToPostfix(infix);

    return 0;
}

OUTPUT:

Enter Infix Expression: A+B$D
Postfix Expression: AB+D$

Enter Infix Expression: UF$GH+I
Postfix Expression: UFGHI+$

Enter Infix Expression: YD$(VG+IU)
Postfix Expression: YDVGIU+$



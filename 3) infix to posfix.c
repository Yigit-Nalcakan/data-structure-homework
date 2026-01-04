#include <stdio.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

/* Stack operations */
void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}

char peek() {
    return stack[top];
}

/* Operator precedence */
int precedence(char op) {
    switch (op) {
        case '^': 
        return 3;
        
        case '*':
        
        case '/': 
        return 2;
        
        case '+':
        
        case '-': 
        return 1;
        
        default:
        return 0;
    }
}

/* Check if operator is right associative */
int isRightAssociative(char op) {
    return op == '^';
}

int main() {
    char infix[MAX], postfix[MAX];
    int i = 0, k = 0;
    char token;

    printf("Enter infix expression: ");
    scanf("%s", infix);

    while ((token = infix[i++]) != '\0') {

        /* Operand → output */
        if (isalnum(token)) {
            postfix[k++] = token;
        }

        /* Left parenthesis → stack */
        else if (token == '(') {
            push(token);
        }

        /* Right parenthesis → pop until '(' */
        else if (token == ')') {
            while (top != -1 && peek() != '(') {
                postfix[k++] = pop();
            }
            pop(); // discard '('
        }

        /* Operator */
        else {
            while (top != -1 &&
                  ((precedence(peek()) > precedence(token)) ||
                  (precedence(peek()) == precedence(token) &&
                   !isRightAssociative(token))) &&
                   peek() != '(') {
                postfix[k++] = pop();
            }
            push(token);
        }
    }

    /* Pop remaining operators */
    while (top != -1) {
        postfix[k++] = pop();
    }

    postfix[k] = '\0';

    printf("Postfix expression: %s\n", postfix);

    return 0;
}

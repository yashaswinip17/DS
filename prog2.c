#include <stdio.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

// Push an operator or parenthesis onto the stack
void push(char item) {
    if (top < MAX - 1) {
        stack[++top] = item;
    }
}

// Pop and return the top item from the stack
char pop() {
    if (top >= 0) {
        return stack[top--];
    }
    return '\0';
}

// Check the precedence of operators
int precedence(char symbol) {
    if (symbol == '*' || symbol == '/') {
        return 2;
    } else if (symbol == '+' || symbol == '-') {
        return 1;
    }
    return 0; // For '(' or other characters
}

// Convert infix expression to postfix
void infixToPostfix(char infix[], char postfix[]) {
    int i = 0, j = 0;
    char ch, poppedItem;

    while (infix[i] != '\0') {
        ch = infix[i];

        // 1. If the character is an operand, add it directly to postfix
        if (isalnum(ch)) {
            postfix[j++] = ch;
        }
        // 2. If it is an opening parenthesis, push it to the stack
        else if (ch == '(') {
            push(ch);
        }
        // 3. If it is a closing parenthesis, pop until '(' is found
        else if (ch == ')') {
            while ((poppedItem = pop()) != '(') {
                postfix[j++] = poppedItem;
            }
        }
        // 4. If it is an operator (+, -, *, /)
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            while (top != -1 && precedence(stack[top]) >= precedence(ch)) {
                postfix[j++] = pop();
            }
            push(ch);
        }
        i++;
    }

    // Pop any remaining operators from the stack
    while (top != -1) {
        postfix[j++] = pop();
    }

    postfix[j] = '\0'; // Null-terminate the postfix string
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter a valid parenthesized infix expression: ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);

    printf("Postfix expression: %s\n", postfix);

    return 0;
}

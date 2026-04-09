#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

// Stack operations
void push(char x) {
    stack[++top] = x;
}

char pop() {
    if (top == -1)
        return -1;
    else
        return stack[top--];
}

// Priority
int priority(char x) {
    if (x == '(')
        return 0;
    if (x == '+' || x == '-')
        return 1;
    if (x == '*' || x == '/')
        return 2;
    return 0;
}

// ---------------- SIMPLE POSTFIX ----------------
void infixToPostfixSimple(char exp[], char result[]) {
    int k = 0;
    top = -1;

    for (int i = 0; exp[i] != '\0'; i++) {

        if (isalnum(exp[i])) {
            result[k++] = exp[i];
        }
        else if (exp[i] == '(') {
            push(exp[i]);
        }
        else if (exp[i] == ')') {
            while (stack[top] != '(')
                result[k++] = pop();
            pop();
        }
        else {
            while (top != -1 && priority(stack[top]) >= priority(exp[i]))
                result[k++] = pop();
            push(exp[i]);
        }
    }

    while (top != -1)
        result[k++] = pop();

    result[k] = '\0';
}

// ---------------- TABLE HEADER ----------------
void displayHeader() {
    printf("=============================================================\n");
    printf("| Step | Symbol | Stack            | Output                |\n");
    printf("=============================================================\n");
}

// ---------------- TABLE ROW ----------------
void displayRow(int step, char symbol, char result[]) {
    printf("| %-4d | %-6c | ", step, symbol);

    for (int i = 0; i <= top; i++)
        printf("%c", stack[i]);

    int len = top + 1;
    for (int i = len; i < 15; i++)
        printf(" ");

    printf("| %-20s |\n", result);
}

// ---------------- POSTFIX WITH TABLE ----------------
void infixToPostfixWithTable(char exp[]) {

    printf("\n📊 STEP-BY-STEP CONVERSION TABLE\n\n");

    char result[MAX] = "";
    int k = 0, step = 1;
    top = -1;

    displayHeader();

    for (int i = 0; exp[i] != '\0'; i++) {

        if (isalnum(exp[i])) {
            result[k++] = exp[i];
            result[k] = '\0';
        }
        else if (exp[i] == '(') {
            push(exp[i]);
        }
        else if (exp[i] == ')') {
            while (stack[top] != '(') {
                result[k++] = pop();
                result[k] = '\0';
            }
            pop();
        }
        else {
            while (top != -1 && priority(stack[top]) >= priority(exp[i])) {
                result[k++] = pop();
                result[k] = '\0';
            }
            push(exp[i]);
        }

        displayRow(step++, exp[i], result);
    }

    while (top != -1) {
        result[k++] = pop();
        result[k] = '\0';
        displayRow(step++, '#', result);
    }

    printf("=============================================================\n");
    printf("✅ Final Postfix Expression: %s\n", result);
}

// ---------------- PREFIX ----------------
void reverse(char exp[]) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(exp) - 1; i < j; i++, j--) {
        temp = exp[i];
        exp[i] = exp[j];
        exp[j] = temp;
    }
}

void infixToPrefix(char exp[]) {
    char temp[MAX], postfix[MAX];

    strcpy(temp, exp);
    reverse(temp);

    for (int i = 0; temp[i]; i++) {
        if (temp[i] == '(')
            temp[i] = ')';
        else if (temp[i] == ')')
            temp[i] = '(';
    }

    infixToPostfixSimple(temp, postfix);
    reverse(postfix);

    printf("Prefix Expression: %s\n", postfix);
}

// ---------------- MAIN ----------------
int main() {
    int choice;
    char exp[MAX], result[MAX];

    printf("\n====================================================\n");
    printf("        MINI PROJECT: EXPRESSION CONVERTER\n");
    printf("====================================================\n");
    printf("   Using Stack (Infix ↔ Postfix ↔ Prefix)\n");
    printf("----------------------------------------------------\n");

    printf("\n👩‍💻 Team Members:\n");
    printf("1. Priyadharshini\n");
    printf("2. Member 2 Name\n");
    printf("3. Member 3 Name\n");

    printf("====================================================\n");

    do {
        printf("\nMenu:\n");
        printf("1. Infix to Postfix\n");
        printf("2. Infix to Prefix\n");
        printf("3. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter Infix Expression: ");
                scanf("%s", exp);

                infixToPostfixSimple(exp, result);

                printf("\n--- Conversion Process ---\n");
                printf("Postfix Expression: %s\n", result);

                infixToPostfixWithTable(exp);
                break;

            case 2:
                printf("Enter Infix Expression: ");
                scanf("%s", exp);
                infixToPrefix(exp);
                break;

            case 3:
                printf("\nThank You... Program Ended!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 3);

    return 0;
} intha code la number input kututha output display aakuma
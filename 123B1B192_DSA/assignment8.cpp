#include <iostream>

using namespace std;

#define MAX 100

int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

string infixToPostfix(string infix)
{
    char stack[MAX];
    int top = -1;
    string postfix;

    for (char token : infix)
    {
        if (isalnum(token))
        {
            postfix += token;
        }
        else if (token == '(')
        {
            stack[++top] = token;
        }
        else if (token == ')')
        {

            while (top != -1 && stack[top] != '(')
            {

                postfix += stack[top--];
            }
            top--;
        }
        else
        {
            while (top != -1 && precedence(token) <=

                                    precedence(stack[top]))
            {

                postfix += stack[top--];
            }
            stack[++top] = token;
        }
    }

    while (top != -1)
    {
        postfix += stack[top--];
    }

    return postfix;
}

string infixToPrefix(string infix)
{
    string reversedInfix;

    for (int i = infix.length() - 1; i >= 0; i--)
    {
        if (infix[i] == '(')
        {

            reversedInfix += ')';
        }
        else if (infix[i] == ')')
        {
            reversedInfix += '(';
        }
        else
        {
            reversedInfix += infix[i];
        }
    }

    string postfix = infixToPostfix(reversedInfix);
    string prefix;

    for (int i = postfix.length() - 1; i >= 0; i--)
    {
        prefix += postfix[i];
    }

    return prefix;
}

int evaluatePostfix(string postfix)
{
    int stack[MAX];
    int top = -1;

    for (char token : postfix)
    {

        if (token >= '0' && token <= '9')
        {
            stack[++top] = token - '0';
        }
        else
        {
            int operand2 = stack[top--];
            int operand1 = stack[top--];
            switch (token)
            {
            case '+':
                stack[++top] = operand1 + operand2;
                break;
            case '-':
                stack[++top] = operand1 - operand2;
                break;
            case '*':
                stack[++top] = operand1 * operand2;
                break;
            case '/':
                stack[++top] = operand1 / operand2;
                break;
            }
        }
    }

    return stack[top];
}

int evaluatePrefix(string prefix)
{
    int stack[MAX];
    int top = -1;

    for (int i = prefix.length() - 1; i >= 0; i--)
    {
        char token = prefix[i];

        if (token >= '0' && token <= '9')
        {
            stack[++top] = token - '0';
        }
        else
        {
            int operand1 = stack[top--];
            int operand2 = stack[top--];
            switch (token)
            {
            case '+':
                stack[++top] = operand1 + operand2;
                break;
            case '-':
                stack[++top] = operand1 - operand2;
                break;
            case '*':
                stack[++top] = operand1 * operand2;
                break;
            case '/':
                stack[++top] = operand1 / operand2;
                break;
            }
        }
    }

    return stack[top];
}

int main()
{
    string infix, postfix, prefix;

    cout << "Enter infix expression: ";

    cin >> infix;

    postfix = infixToPostfix(infix);
    prefix = infixToPrefix(infix);

    cout << "Postfix: " << postfix << endl;
    cout << "Prefix: " << prefix << endl;

    cout << "Evaluating Postfix: " << evaluatePostfix(postfix) << endl;
    cout << "Evaluating Prefix: " << evaluatePrefix(prefix) << endl;

    return 0;
}
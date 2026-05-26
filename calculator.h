#pragma once

const int SIZE = 200;

void skipSpaces(char* expression, int& index)
{
    while (expression[index] == ' ')
    {
        index++;
    }
}

bool isDigit(char symbol)
{
    return symbol >= '0' && symbol <= '9';
}

double getNumber(char* expression, int& index)
{
    skipSpaces(expression, index);

    double number = 0;

    while (isDigit(expression[index]))
    {
        number = number * 10 + (expression[index] - '0');
        index++;
    }

    if (expression[index] == '.')
    {
        index++;

        double k = 0.1;

        while (isDigit(expression[index]))
        {
            number = number + (expression[index] - '0') * k;
            k = k / 10;
            index++;
        }
    }

    return number;
}

double calculateExpression(char* expression, int& index);

double calculateBracketOrNumber(char* expression, int& index)
{
    skipSpaces(expression, index);

    if (expression[index] == '(')
    {
        index++;

        double result = calculateExpression(expression, index);

        skipSpaces(expression, index);

        if (expression[index] == ')')
        {
            index++;
        }

        return result;
    }

    return getNumber(expression, index);
}

double calculateMultiplicationDivision(char* expression, int& index)
{
    double result = calculateBracketOrNumber(expression, index);

    while (true)
    {
        skipSpaces(expression, index);

        if (expression[index] == '*')
        {
            index++;
            result = result * calculateBracketOrNumber(expression, index);
        }
        else if (expression[index] == '/')
        {
            index++;
            result = result / calculateBracketOrNumber(expression, index);
        }
        else
        {
            break;
        }
    }

    return result;
}

double calculateExpression(char* expression, int& index)
{
    double result = calculateMultiplicationDivision(expression, index);

    while (true)
    {
        skipSpaces(expression, index);

        if (expression[index] == '+')
        {
            index++;
            result = result + calculateMultiplicationDivision(expression, index);
        }
        else if (expression[index] == '-')
        {
            index++;
            result = result - calculateMultiplicationDivision(expression, index);
        }
        else
        {
            break;
        }
    }

    return result;
}

void runCalculator()
{
    char expression[SIZE];

    cout << "Enter expression: ";
    cin.getline(expression, SIZE);

    int index = 0;

    double result = calculateExpression(expression, index);

    cout << "Result: " << result << endl;
}
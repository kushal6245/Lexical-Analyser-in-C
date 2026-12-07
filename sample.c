#include <stdio.h>
#include <stdlib.h>

/* Global variables */
int global_count = 100;
float pi = 3.14159;
char grade = 'A';

/* Function declaration */
int calculate(int a, int b);

int main()
{
    // Variable declarations
    int num1 = 10;
    int num2 = 20;
    int result = 0;

    float average = 25.50;
    double percentage = 98.75;

    char ch = 'K';
    char *message = "Hello Lexical Analyser";

    // Arithmetic operators
    result = num1 + num2;
    result = num1 - num2;
    result = num1 * num2;
    result = num1 / num2;
    result = num1 % num2;

    // Relational operators
    if (num1 < num2)
    {
        printf("num1 is smaller\n");
    }

    if (num1 > num2)
    {
        printf("num1 is greater\n");
    }

    if (num1 == num2)
    {
        printf("Equal\n");
    }

    if (num1 != num2)
    {
        printf("Not equal\n");
    }

    // Logical operators
    if (num1 > 0 && num2 > 0)
    {
        printf("Both positive\n");
    }

    if (num1 > 0 || num2 < 0)
    {
        printf("Logical OR\n");
    }

    if (!result)
    {
        printf("Result is zero\n");
    }

    // Assignment operators
    num1 += 5;
    num1 -= 2;
    num1 *= 3;
    num1 /= 2;
    num1 %= 4;

    // Increment and decrement
    num1++;
    num2--;
    ++num1;
    --num2;

    // Conditional statements
    if (num1 > num2)
    {
        result = 1;
    }
    else
    {
        result = 0;
    }

    // Loop
    for (int i = 0; i < 5; i++)
    {
        printf("Iteration: %d\n", i);
    }

    // While loop
    int counter = 0;

    while (counter < 3)
    {
        counter++;
    }

    // Switch statement
    switch (grade)
    {
        case 'A':
            printf("Excellent\n");
            break;

        case 'B':
            printf("Good\n");
            break;

        default:
            printf("Average\n");
    }

    // Bitwise operators
    int x = 5;
    int y = 3;

    int and_result = x & y;
    int or_result = x | y;
    int xor_result = x ^ y;
    int left_shift = x << 1;
    int right_shift = x >> 1;

    // Special symbols
    int array[5] = {1, 2, 3, 4, 5};

    // Function call
    result = calculate(num1, num2);

    printf("Result: %d\n", result);
    printf("Average: %f\n", average);
    printf("Percentage: %lf\n", percentage);
    printf("Character: %c\n", ch);
    printf("Message: %s\n", message);

    return 0;
}

/* Function definition */
int calculate(int a, int b)
{
    return a + b;
}
#include <stdio.h>
#include <time.h>

int jode(int a, int b)
{
  return a + b;
}
int ghataue(int a, int b)
{
  if (a > b)
  {
    return a - b;
  } else {
    return b - a;
  }
}
int multiply(int a, int b)
{
  return a * b;
}
int division(int a, int b)
{
  if (b != 0)
  {
    return a / b;
  } else {
    printf("Error: Division by zero!\n");
    return 0; // Return 0 or handle the error as needed
  }
}
int main()
{
  int jod = jode(5, 3);
  int ghatau = ghataue(10, 15);
  int product = multiply(5, 2);
  int quotient = division(10, 2);
  printf("The Sum is: %d\n", jod);
  printf("The Quotient is: %d\n", quotient);
  printf("The difference is: %d\n", ghatau);
  printf("The product is: %d\n", product);
  return 0;
}

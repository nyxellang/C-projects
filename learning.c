#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int len(char *s) {
  int length = 0;
  while (s[length] != '\0') {
    length++;
  }
  printf("your string is %d bytes long \n", length);
  return length;
}

struct food_place {
  char *name;
  float price;
  int speed;
};

struct food_place food = {"food fort", 16000.99, 175};

int main(void) {
  fprintf(stdout, "Hello, world!\n");
  printf("Name: %s \n", food.name);

  len("Hello my name is muhammed!");

  char s[] = "Hello world";
  char t[50];
  strcpy(t, s);
  t[0] = 'z';
  printf("%s and %s \n", t, s);

  char *z = "Hello, world!";
  printf("The string is %zu bytes long.\n", strlen(z));

  printf("\n");
  int a = rand() % 12;
  int j = 99;
  printf("%p", &j);

  switch (a) {
  case 1:
    printf("\nthis is showing because a is 1\n");
    break;

  case 2:
    printf("\nthis is showing because a is 2\n");
    break;

  case 3:
    printf("this is showing because a is 3");
    break;

  case 4:
    printf("\nthis is showing because a is 4\n");
    break;

  default:
    printf("\nthis is showing because a is 5 or bigger and im too tired to do "
           "the rest\n");
    break;
  }

  printf("a is here its a rand() cool a=%d and its between 0 to 12\n", a);

  return 0;
}

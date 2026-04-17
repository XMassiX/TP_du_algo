#include <stdio.h>

int coDigits(int n) {
    if (n == 0)
        return 0;
 return 1 + coDigits(n / 10);
}

int main() {
    int num;
   printf("Enter a numbre: ");
    scanf("%d", &num);
 if (num == 0) {
     printf("The numbre of digits is: 1\n");
  } else {
      if (num < 0)
        num = -num;
        printf("The numbre of digits is: %d\n", coDigits(num));
    }
    return 0;
}

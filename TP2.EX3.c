#include <stdio.h>

char findUppe(char *str) {
    if (*str == '\0')
        return '\0';
    if (*str >= 'A' && *str <= 'Z')
        return *str;
    return findtUppe(str + 1);
}

int main() {
    char str[999];
    printf("Enter a texte: ");
    fgets(str, sizeof(str), stdin);

    char result = findUppe(str);

    if (result != '\0')
        printf("Output: %c\n", result);
    else
        printf("No uppercase letter found\n");

    return 0;
}

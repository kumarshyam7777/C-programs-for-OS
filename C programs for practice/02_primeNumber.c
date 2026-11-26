#include <stdio.h>

int main() {
    int num, temp = 0;

    printf("Enter the number: ");
    scanf("%d", &num);

    if (num < 0) {
        printf("The number is negative number");
        return 0;
    }

    if (num <= 1) {
        printf("The number is not a prime number");
        return 0;
    }

    for (int i = 2; i <= num - 1; i++) {
        if (num % i == 0) {
            temp++;
        }
    }

    if (temp == 0) {
        printf("The number is a prime number");
    } else {
        printf("The number is not a prime number");
    }

    return 0;
}
#include <stdio.h>
int main() {
    // take input from the user
    int num;
    printf("Enter a number: ");
    scanf("%d", &num);
    for(int i= 1;i <=10;i++) {
        printf("The multiplication table of %d is: %d\n", num);
    }
    // print the multiplication table
    for (int i = 1; i <= 10; i++) {
        printf("%d * %d = %d\n", num, i, i*num);
    }
    return 0;
}
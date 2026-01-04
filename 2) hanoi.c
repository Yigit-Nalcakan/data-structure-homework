#include <stdio.h>

int cnt = 0;

void Hanoi(int n, char from, char to, char aux) {
    if (n == 0) {
        return;
    }
    if (n == 1) {
        printf("Move 1 from %c to %c\n", from, to);
        cnt++;
        return;
    }
    Hanoi(n - 1, from, aux, to);
    printf("Move %d from %c to %c\n", n, from, to);
    cnt++;
    Hanoi(n - 1, aux, to, from);
}

int main(void) {
    int n = 4;
    Hanoi(n, 'A', 'C', 'B');
    printf("\nTotal Moves: %d\n", cnt);
    return 0;
}
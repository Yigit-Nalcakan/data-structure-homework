#include <stdio.h>
#include <math.h>

#define MAX 100

int heap[MAX];
int size = 0;

/* Utility functions */
int parent(int i) { return (i - 1) / 2; }
int left(int i)   { return 2 * i + 1; }
int right(int i)  { return 2 * i + 2; }

int level(int i) {
    return (int)log2(i + 1);
}

int isMinLevel(int i) {
    return level(i) % 2 == 0;
}

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

/* Bubble up functions */
void bubbleUpMin(int i) {
    while (i >= 3) {
        int gp = parent(parent(i));
        if (heap[i] < heap[gp]) {
            swap(&heap[i], &heap[gp]);
            i = gp;
        } else break;
    }
}

void bubbleUpMax(int i) {
    while (i >= 3) {
        int gp = parent(parent(i));
        if (heap[i] > heap[gp]) {
            swap(&heap[i], &heap[gp]);
            i = gp;
        } else break;
    }
}

void insert(int value) {
    heap[size] = value;
    int i = size;
    size++;

    if (i == 0) return;

    int p = parent(i);

    if (isMinLevel(i)) {
        if (heap[i] > heap[p]) {
            swap(&heap[i], &heap[p]);
            bubbleUpMax(p);
        } else {
            bubbleUpMin(i);
        }
    } else {
        if (heap[i] < heap[p]) {
            swap(&heap[i], &heap[p]);
            bubbleUpMin(p);
        } else {
            bubbleUpMax(i);
        }
    }
}

/* Trickle down helpers */
int minDescendant(int i) {
    int m = i;
    int c[6] = {
        left(i), right(i),
        left(left(i)), right(left(i)),
        left(right(i)), right(right(i))
    };

    for (int k = 0; k < 6; k++) {
        if (c[k] < size && heap[c[k]] < heap[m])
            m = c[k];
    }
    return m;
}

int maxDescendant(int i) {
    int m = i;
    int c[6] = {
        left(i), right(i),
        left(left(i)), right(left(i)),
        left(right(i)), right(right(i))
    };

    for (int k = 0; k < 6; k++) {
        if (c[k] < size && heap[c[k]] > heap[m])
            m = c[k];
    }
    return m;
}

void trickleDownMin(int i) {
    while (left(i) < size) {
        int m = minDescendant(i);
        if (m >= left(left(i))) {
            if (heap[m] < heap[i]) {
                swap(&heap[m], &heap[i]);
                int p = parent(m);
                if (heap[m] > heap[p])
                    swap(&heap[m], &heap[p]);
                i = m;
            } else break;
        } else {
            if (heap[m] < heap[i])
                swap(&heap[m], &heap[i]);
            break;
        }
    }
}

void trickleDownMax(int i) {
    while (left(i) < size) {
        int m = maxDescendant(i);
        if (m >= left(left(i))) {
            if (heap[m] > heap[i]) {
                swap(&heap[m], &heap[i]);
                int p = parent(m);
                if (heap[m] < heap[p])
                    swap(&heap[m], &heap[p]);
                i = m;
            } else break;
        } else {
            if (heap[m] > heap[i])
                swap(&heap[m], &heap[i]);
            break;
        }
    }
}

void deleteMin() {
    if (size == 0) return;
    heap[0] = heap[size - 1];
    size--;
    trickleDownMin(0);
}

void deleteMax() {
    if (size <= 1) {
        size--;
        return;
    }

    int maxIndex = (size == 2) ? 1 :
        (heap[1] > heap[2] ? 1 : 2);

    heap[maxIndex] = heap[size - 1];
    size--;

    trickleDownMax(maxIndex);
}

/* Display heap */
void display() {
    for (int i = 0; i < size; i++)
        printf("%d ", heap[i]);
    printf("\n");
}

/* Main */
int main() {
    insert(10);
    insert(5);
    insert(30);
    insert(20);
    insert(40);
    insert(15);

    printf("Min-Max Heap: ");
    display();

    printf("Delete Min\n");
    deleteMin();
    display();

    printf("Delete Max\n");
    deleteMax();
    display();

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

// Sort function (Bubble Sort)
void sort(int a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}

// FCFS
void FCFS(int req[], int n, int head) {
    int total = 0;

    printf("\n--- FCFS ---\n");
    for (int i = 0; i < n; i++) {
        total += abs(req[i] - head);
        head = req[i];
    }

    printf("Total Seek Time = %d\n", total);
}

// SCAN
void SCAN(int req[], int n, int head, int size) {
    int left[100], right[100], l = 0, r = 0, total = 0;

    for (int i = 0; i < n; i++)
        (req[i] < head) ? (left[l++] = req[i]) : (right[r++] = req[i]);

    sort(left, l);
    sort(right, r);

    printf("\n--- SCAN ---\n");

    // Move right
    for (int i = 0; i < r; i++) {
        total += abs(right[i] - head);
        head = right[i];
    }

    // Go to end
    total += abs((size - 1) - head);
    head = size - 1;

    // Move left
    for (int i = l - 1; i >= 0; i--) {
        total += abs(left[i] - head);
        head = left[i];
    }

    printf("Total Seek Time = %d\n", total);
}

// C-SCAN
void CSCAN(int req[], int n, int head, int size) {
    int left[100], right[100], l = 0, r = 0, total = 0;

    for (int i = 0; i < n; i++)
        (req[i] < head) ? (left[l++] = req[i]) : (right[r++] = req[i]);

    sort(left, l);
    sort(right, r);

    printf("\n--- C-SCAN ---\n");

    // Move right
    for (int i = 0; i < r; i++) {
        total += abs(right[i] - head);
        head = right[i];
    }

    // Go to end
    total += abs((size - 1) - head);

    // Jump to start
    total += (size - 1);
    head = 0;

    // Continue from start
    for (int i = 0; i < l; i++) {
        total += abs(left[i] - head);
        head = left[i];
    }

    printf("Total Seek Time = %d\n", total);
}

// Main
int main() {
    int req[100], n, head, size;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request sequence:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &size);

    FCFS(req, n, head);
    SCAN(req, n, head, size);
    CSCAN(req, n, head, size);

    return 0;
}
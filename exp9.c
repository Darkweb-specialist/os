#include <stdio.h>

// Print table
void printTable(int f, int mem[], int page, int hit, int step) {
    printf("%2d | %2d | ", step + 1, page);
    for (int i = 0; i < f; i++)
        (mem[i] == -1) ? printf("- ") : printf("%2d ", mem[i]);
    printf(hit ? "| HIT\n" : "| MISS\n");
}

// FIFO
void FIFO(int p[], int n, int f) {
    int mem[10], faults = 0, hits = 0, rear = 0;

    for (int i = 0; i < f; i++) mem[i] = -1;
    printf("Step | Page | Frames | Status\n");

    for (int i = 0; i < n; i++) {
        int hit = 0;

        for (int j = 0; j < f; j++)
            if (mem[j] == p[i]) { hit = 1; hits++; break; }

        if (!hit) {
            mem[rear] = p[i];
            rear = (rear + 1) % f;
            faults++;
        }

        printTable(f, mem, p[i], hit, i);
    }

    printf("\nTotal Page Faults: %d, Page Hits: %d\n", faults, hits);
}

// LRU
void LRU(int p[], int n, int f) {
    int mem[10], recent[10], faults = 0, hits = 0;

    for (int i = 0; i < f; i++) mem[i] = recent[i] = -1;
    printf("Step | Page | Frames | Status\n");

    for (int i = 0; i < n; i++) {
        int hit = 0;

        for (int j = 0; j < f; j++)
            if (mem[j] == p[i]) {
                hit = 1; hits++; recent[j] = i; break;
            }

        if (!hit) {
            int pos = 0, min = 9999;

            for (int j = 0; j < f; j++) {
                if (mem[j] == -1) { pos = j; break; }
                if (recent[j] < min) { min = recent[j]; pos = j; }
            }

            mem[pos] = p[i];
            recent[pos] = i;
            faults++;
        }

        printTable(f, mem, p[i], hit, i);
    }

    printf("\nTotal Page Faults: %d, Page Hits: %d\n", faults, hits);
}

// Optimal
void Optimal(int p[], int n, int f) {
    int mem[10], faults = 0, hits = 0;

    for (int i = 0; i < f; i++) mem[i] = -1;
    printf("Step | Page | Frames | Status\n");

    for (int i = 0; i < n; i++) {
        int hit = 0;

        for (int j = 0; j < f; j++)
            if (mem[j] == p[i]) { hit = 1; hits++; break; }

        if (!hit) {
            int pos = -1, far = i;

            for (int j = 0; j < f; j++) {
                int k;
                for (k = i + 1; k < n; k++)
                    if (mem[j] == p[k]) break;

                if (k == n) { pos = j; break; }
                if (k > far) { far = k; pos = j; }
            }

            if (pos == -1) pos = 0;
            mem[pos] = p[i];
            faults++;
        }

        printTable(f, mem, p[i], hit, i);
    }

    printf("\nTotal Page Faults: %d, Page Hits: %d\n", faults, hits);
}

// Main
int main() {
    int p[50], n, f;

    printf("Enter the number of pages: ");
    scanf("%d", &n);

    printf("Enter the number of frames: ");
    scanf("%d", &f);

    printf("Enter the page reference string: ");
    for (int i = 0; i < n; i++) scanf("%d", &p[i]);

    printf("\n===== FIFO Page Replacement =====\n");
    FIFO(p, n, f);

    printf("\n===== LRU Page Replacement =====\n");
    LRU(p, n, f);

    printf("\n===== Optimal Page Replacement =====\n");
    Optimal(p, n, f);

    return 0;
}
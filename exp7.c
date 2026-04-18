#include <stdio.h>

int main() {
    int n = 5, m = 3, i, j, k;

    // Allocation Matrix
    int alloc[5][3] = {
        {0, 1, 0},
        {2, 0, 0},
        {4, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };

    // Maximum Matrix
    int max[5][3] = {
        {7, 5, 3},
        {3, 5, 2},
        {9, 0, 3},
        {2, 2, 2},
        {4, 5, 3}
    };

    // Available Resources
    int avail[3] = {3, 3, 2};

    int need[5][3];
    int finish[5] = {0};
    int ans[5];
    int ind = 0;

    // Calculate Need Matrix
    for(i = 0; i < n; i++) {
        for(j = 0; j < m; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    // Banker's Algorithm
    for(k = 0; k < n; k++) {
        for(i = 0; i < n; i++) {
            if(finish[i] == 0) {

                int flag = 0;

                for(j = 0; j < m; j++) {
                    if(need[i][j] > avail[j]) {
                        flag = 1;
                        break;
                    }
                }

                if(flag == 0) {
                    ans[ind++] = i;

                    for(j = 0; j < m; j++) {
                        avail[j] += alloc[i][j];
                    }

                    finish[i] = 1;
                }
            }
        }
    }

    // Print Safe Sequence
    printf("Following is the SAFE Sequence:\n");
    for(i = 0; i < n - 1; i++) {
        printf("P%d -> ", ans[i]);
    }
    printf("P%d\n", ans[n - 1]);

    // Display Need Matrix
    printf("\nSafe Sequence Matrix (Need Matrix):\n");
    printf("Process\tR1\tR2\tR3\n");

    for(i = 0; i < n; i++) {
        printf("P%d\t", i);
        for(j = 0; j < m; j++) {
            printf("%d\t", need[i][j]);
        }
        printf("\n");
    }

    return 0;
}
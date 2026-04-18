#include <stdio.h>

int main() {
    int blocks[10], processes[10];
    int allocation[10];
    int nb, np, i, j, choice;

    printf("Enter number of blocks: ");
    scanf("%d", &nb);

    printf("Enter number of processes: ");
    scanf("%d", &np);

    printf("Enter block sizes:\n");
    for(i = 0; i < nb; i++) {
        scanf("%d", &blocks[i]);
    }

    printf("Enter process sizes:\n");
    for(i = 0; i < np; i++) {
        scanf("%d", &processes[i]);
    }

    printf("\n1. First Fit\n2. Best Fit\n3. Worst Fit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    // Initialize allocation
    for(i = 0; i < np; i++) {
        allocation[i] = -1;
    }

    // FIRST FIT
    if(choice == 1) {
        for(i = 0; i < np; i++) {
            for(j = 0; j < nb; j++) {
                if(blocks[j] >= processes[i]) {
                    allocation[i] = j;
                    blocks[j] -= processes[i];
                    break;
                }
            }
        }
    }

    // BEST FIT
    else if(choice == 2) {
        for(i = 0; i < np; i++) {
            int best = -1;

            for(j = 0; j < nb; j++) {
                if(blocks[j] >= processes[i]) {
                    if(best == -1 || blocks[j] < blocks[best]) {
                        best = j;
                    }
                }
            }

            if(best != -1) {
                allocation[i] = best;
                blocks[best] -= processes[i];
            }
        }
    }

    // WORST FIT
    else if(choice == 3) {
        for(i = 0; i < np; i++) {
            int worst = -1;

            for(j = 0; j < nb; j++) {
                if(blocks[j] >= processes[i]) {
                    if(worst == -1 || blocks[j] > blocks[worst]) {
                        worst = j;
                    }
                }
            }

            if(worst != -1) {
                allocation[i] = worst;
                blocks[worst] -= processes[i];
            }
        }
    }

    else {
        printf("Invalid choice");
        return 0;
    }

    // Output
    printf("\nProcess No\tProcess Size\tBlock No\n");

    for(i = 0; i < np; i++) {
        printf("%d\t\t%d\t\t", i + 1, processes[i]);

        if(allocation[i] != -1)
            printf("%d\n", allocation[i] + 1);
        else
            printf("Not Allocated\n");
    }

    return 0;
}
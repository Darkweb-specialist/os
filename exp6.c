#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 5

int mutex = 1;
int full = 0;
int empty = BUFFER_SIZE;

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;
int x = 0;

// Display buffer state
void display() {
    printf("\nBuffer: [ ");
    for(int i = 0; i < BUFFER_SIZE; i++) {
        if(buffer[i] == -1)
            printf("_ ");   // show empty slot clearly
        else
            printf("%d ", buffer[i]);
    }
    printf("]");
    printf("\nFull: %d | Empty: %d | Mutex: %d\n", full, empty, mutex);
}

// Producer
void producer() {
    mutex--;

    x++;
    buffer[in] = x;
    printf("\nProducer produces item %d at %d", x, in);

    in = (in + 1) % BUFFER_SIZE;

    full++;
    empty--;

    mutex++;

    display();
}

// Consumer
void consumer() {
    mutex--;

    int item = buffer[out];
    printf("\nConsumer consumes item %d from %d", item, out);

    buffer[out] = -1;   // mark as empty instead of 0
    out = (out + 1) % BUFFER_SIZE;

    full--;
    empty++;

    mutex++;

    display();
}

int main() {
    int n;

    // Initialize buffer with -1 (empty)
    for(int i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = -1;
    }

    printf("\nPress 1 for Producer\nPress 2 for Consumer\nPress 3 for Exit");

    while(1) {
        printf("\nEnter your choice: ");
        scanf("%d", &n);

        switch(n) {
            case 1:
                if((mutex == 1) && (empty != 0)) {
                    producer();
                } else {
                    printf("\nBuffer is full or locked");
                }
                break;

            case 2:
                if((mutex == 1) && (full != 0)) {
                    consumer();
                } else {
                    printf("\nBuffer is empty or locked");
                }
                break;

            case 3:
                exit(0);

            default:
                printf("\nInvalid choice");
        }
    }

    return 0;
}

#include <stdio.h>

#define MAX 100

void displayFrames(int frames[], int capacity) {
    for (int i = 0; i < capacity; i++) {
        if (frames[i] == -1)
            printf("- ");
        else
            printf("%d ", frames[i]);
    }
    printf("\n");
}

void FIFO(int pages[], int n, int capacity) {
    int frames[MAX];
    int next = 0;
    int faults = 0;

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    printf("\n===== FIFO =====\n");

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < capacity; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        if (!found) {
            frames[next] = pages[i];
            next = (next + 1) % capacity;
            faults++;
            printf("Page %d: Fault | ", pages[i]);
        } else {
            printf("Page %d: Hit | ", pages[i]);
        }

        displayFrames(frames, capacity);
    }

    printf("Total Page Faults: %d\n", faults);
}

void LRU(int pages[], int n, int capacity) {
    int frames[MAX];
    int lastUsed[MAX];
    int faults = 0;

    for (int i = 0; i < capacity; i++) {
        frames[i] = -1;
        lastUsed[i] = -1;
    }

    printf("\n===== LRU =====\n");

    for (int i = 0; i < n; i++) {
        int found = -1;

        for (int j = 0; j < capacity; j++) {
            if (frames[j] == pages[i]) {
                found = j;
                break;
            }
        }

        if (found != -1) {
            lastUsed[found] = i;
            printf("Page %d: Hit | ", pages[i]);
        } else {
            int replace = -1;

            for (int j = 0; j < capacity; j++) {
                if (frames[j] == -1) {
                    replace = j;
                    break;
                }
            }

            if (replace == -1) {
                replace = 0;

                for (int j = 1; j < capacity; j++) {
                    if (lastUsed[j] < lastUsed[replace])
                        replace = j;
                }
            }

            frames[replace] = pages[i];
            lastUsed[replace] = i;

            faults++;

            printf("Page %d: Fault | ", pages[i]);
        }

        displayFrames(frames, capacity);
    }

    printf("Total Page Faults: %d\n", faults);
}

int main() {
    int pages[MAX];
    int n, capacity;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of pages!\n");
        return 1;
    }

    printf("Enter page reference sequence:\n");

    for (int i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &capacity);

    if (capacity < 1 || capacity > MAX) {
        printf("Invalid frame capacity!\n");
        return 1;
    }

    FIFO(pages, n, capacity);
    LRU(pages, n, capacity);

    return 0;
}

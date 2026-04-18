#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define HEARTBEAT_FILE "/tmp/worker2_hb.txt"

int main() {
    FILE *fp;
    int heartbeat_count = 0;

    printf("=====================================\n");
    printf("   WORKER2 STARTED\n");
    printf("   Sending heartbeat, then simulating failure...\n");
    printf("=====================================\n");

    sleep(2); // Delay before starting

    while (1) {
        heartbeat_count++;

        // Fail after 4 heartbeats for clear demo
        if (heartbeat_count > 4) {
            printf("\n[WORKER2] Simulating task failure...\n");
            printf("[WORKER2] Worker2 stopped sending heartbeat.\n");
            sleep(2); // Delay before termination for visibility
            break;
        }

        fp = fopen(HEARTBEAT_FILE, "w");
        if (fp == NULL) {
            perror("fopen");
            return EXIT_FAILURE;
        }

        fprintf(fp, "%ld", time(NULL));
        fclose(fp);

        printf("[WORKER2] Heartbeat #%d sent.\n", heartbeat_count);

        // Extra delay for clear visibility
        sleep(3);
    }

    printf("[WORKER2] Worker2 terminated (simulated failure).\n");
    return 0;
}

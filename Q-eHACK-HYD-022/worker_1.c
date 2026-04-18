#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define HEARTBEAT_FILE "/tmp/worker1_hb.txt"

int main() {
    FILE *fp;
    int heartbeat_count = 0;

    printf("=====================================\n");
    printf("   WORKER1 STARTED\n");
    printf("   Sending heartbeat continuously...\n");
    printf("=====================================\n");

    sleep(2); // Delay before starting

    while (1) {
        heartbeat_count++;

        fp = fopen(HEARTBEAT_FILE, "w");
        if (fp == NULL) {
            perror("fopen");
            return EXIT_FAILURE;
        }

        fprintf(fp, "%ld", time(NULL));
        fclose(fp);

        printf("[WORKER1] Heartbeat #%d sent.\n", heartbeat_count);

        // Extra delay for clear visibility
        sleep(3);
    }

    return 0;
}

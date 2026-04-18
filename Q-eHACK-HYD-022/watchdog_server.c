#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define TIMEOUT_SECONDS 8
#define NUM_TASKS 3

const char *heartbeat_files[NUM_TASKS] = {
    "/tmp/worker1_hb.txt",
    "/tmp/worker2_hb.txt",
    "/tmp/worker3_hb.txt"
};

const char *task_names[NUM_TASKS] = {
    "Worker1",
    "Worker2",
    "Worker3"
};

int main() {
    FILE *fp;
    long last_heartbeat;
    long current_time;
    int i;

    printf("====================================================\n");
    printf("   MULTI-TASK WATCHDOG SERVER STARTED\n");
    printf("   Monitoring Worker1, Worker2, Worker3\n");
    printf("   Timeout = %d seconds\n", TIMEOUT_SECONDS);
    printf("====================================================\n");

    // Give time before first check
    sleep(2);

    while (1) {
        current_time = time(NULL);

        printf("\n----------------------------------------------------\n");
        printf("[WATCHDOG] Checking all task heartbeats...\n");
        printf("----------------------------------------------------\n");

        for (i = 0; i < NUM_TASKS; i++) {
            fp = fopen(heartbeat_files[i], "r");

            if (fp != NULL) {
                fscanf(fp, "%ld", &last_heartbeat);
                fclose(fp);

                if ((current_time - last_heartbeat) <= TIMEOUT_SECONDS) {
                    printf("[WATCHDOG] %s is ALIVE (last heartbeat = %ld)\n",
                           task_names[i], last_heartbeat);
                } else {
                    printf("\n[WATCHDOG] WARNING: %s FAILURE DETECTED!\n", task_names[i]);
                    printf("[WATCHDOG] No heartbeat for more than %d seconds.\n", TIMEOUT_SECONDS);
                    printf("[WATCHDOG] Recovering %s...\n", task_names[i]);

                    // Extra recovery delay for visibility
                    sleep(3);

                    printf("[WATCHDOG] %s restart action simulated successfully.\n", task_names[i]);
                    printf("[WATCHDOG] Monitoring continues...\n\n");
                }
            } else {
                printf("[WATCHDOG] %s heartbeat file not found yet.\n", task_names[i]);
            }

            // Small gap between task checks for clear display
            sleep(1);
        }

        // Slow down next monitoring cycle for demo visibility
        printf("[WATCHDOG] Next heartbeat check after 3 seconds...\n");
        sleep(3);
    }

    return 0;
}

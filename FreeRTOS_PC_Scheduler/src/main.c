#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "scheduler.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Kullanim: %s giris.txt\n", argv[0]);
        return 1;
    }

    Job* jobs = NULL;
    int jobCount = loadJobs(argv[1], &jobs);
    if (jobCount < 0) return 1;

    schedulerInit(jobs, jobCount);

    xTaskCreate(vSchedulerTask, "Scheduler", 4096, NULL, 2, NULL);

    vTaskStartScheduler();

    schedulerCleanup();

    return 0;
}

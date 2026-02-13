#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

Job* jobs = NULL;
int jobCount = 0;
int completedCount = 0;
int simTime = 0;

// Renk kodlari (ANSI Escape Codes)
const char* COLORS[] = {
    "\033[0;31m", // Kirmizi
    "\033[0;32m", // Yesil
    "\033[0;33m", // Sari
    "\033[0;34m", // Mavi
    "\033[0;35m", // Magenta
    "\033[0;36m", // Cyan
    "\033[1;31m", // Parlak Kirmizi
    "\033[1;32m", // Parlak Yesil
    "\033[1;33m", // Parlak Sari
    "\033[1;34m", // Parlak Mavi
    "\033[1;35m", // Parlak Magenta
    "\033[1;36m", // Parlak Cyan
};
const int NUM_COLORS = 12;
const char* RESET_COLOR = "\033[0m";
static int next_color_index = 0;

// Odevde tam olarak 4 oncelikli sistemden bahsedilmesine ragmen
// Ornek ciktida priority sonsuza kadar dusmeye (sayisal olarak artmaya)
// Devam ediyordu, ama biz odevde anlatilan ve gorsellerle gosterilen
// Yapiya gore tasarladik, en dogru yaklasimin bu olduguna inaniyoruz
JobQueue queues[4];

// Dosyadaki satir sayisini sayar
static int countLines(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) return -1;

    int count = 0;
    char line[32];

    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) > 1) count++;
    }

    fclose(file);
    return count;
}

// Job'lari dosyadan yukler: varisZamani, oncelik, patlamaZamani
int loadJobs(const char* filename, Job** outJobs) {
    int lineCount = countLines(filename);
    if (lineCount <= 0) {
        printf("HATA: Dosya acilamadi veya bos: %s\n", filename);
        return 1;
    }

    *outJobs = malloc(lineCount * sizeof(Job));

    FILE* file = fopen(filename, "r");
    int count = 0;
    char line[32];

    while (fgets(line, sizeof(line), file)) {
        int arrival, priority, burst;

        if (strlen(line) <= 1) continue;

        if (sscanf(line, "%d, %d, %d", &arrival, &priority, &burst) == 3) {
            (*outJobs)[count].id = count;
            (*outJobs)[count].arrivalTime = arrival;
            (*outJobs)[count].priority = priority;
            (*outJobs)[count].burstTime = burst;
            (*outJobs)[count].remainingTime = burst;
            (*outJobs)[count].waitStartTime = arrival;
            (*outJobs)[count].state = JOB_NEW;
            (*outJobs)[count].taskHandle = NULL;
            (*outJobs)[count].color = NULL; // Renk sonradan atanacak
            count++;
        }
    }

    fclose(file);
    return count;
}

// Kuyruk olusturur
void initQueue(JobQueue* q, int capacity) {
    q->items = malloc(capacity * sizeof(Job*));
    q->head = 0;
    q->tail = 0;
    q->size = 0;
    q->capacity = capacity;
}

// Kuyruk bellegini serbest birakir
void freeQueue(JobQueue* q) {
    free(q->items);
    q->items = NULL;
}

// Kuyruga job ekler
void enqueue(JobQueue* q, Job* job) {
    if (q->size >= q->capacity) return;
    q->items[q->tail] = job;
    q->tail = (q->tail + 1) % q->capacity;
    q->size++;
}

// Kuyruktan job cikarir
Job* dequeue(JobQueue* q) {
    if (q->size == 0) return NULL;
    Job* job = q->items[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->size--;
    return job;
}

static void printStatus(const char* status, Job* job) {
    // Eger job'a henuz renk atanmamissa siradaki rengi ata
    if (job->color == NULL) {
        job->color = COLORS[next_color_index % NUM_COLORS];
        next_color_index++;
    }

    // Format: Renk + Zaman + Tab + Durum + Tab + (id + oncelik + sure) + Reset
    printf("%s%d.0000 sn\tproses %-12s\t(id:%04d\töncelik:%d\tkalan süre:%d sn)%s\n",
           job->color,
           simTime,
           status,
           job->id,
           job->priority,
           job->remainingTime,
           RESET_COLOR
    );
}

// Timeout kontrolu
static void checkTimeouts(void) {
    for (int i = 0; i < jobCount; i++) {
        Job* job = &jobs[i];
        if (job->state == JOB_READY) {
            if (simTime - job->waitStartTime >= 20) {
                job->state = JOB_TERMINATED;
                printStatus("zamanasimi", job);
                completedCount++;
                if (job->taskHandle != NULL) {
                    vTaskDelete(job->taskHandle);
                    job->taskHandle = NULL;
                }
            }
        }
    }
}

// Varis zamani gelen joblari kuyruklara ekle
static void checkArrivals(void) {
    for (int i = 0; i < jobCount; i++) {
        if (jobs[i].arrivalTime == simTime && jobs[i].state == JOB_NEW) {
            xTaskCreate(vJobTask, "Job", 512, NULL, 1, &jobs[i].taskHandle);
            vTaskSuspend(jobs[i].taskHandle);
            jobs[i].state = JOB_READY;
            enqueue(&queues[jobs[i].priority], &jobs[i]);
        }
    }
}

// 0 onceligindeki kuyruklara ait gercek zamanli isleri calistiran mantik
static void runRTJob(Job* job) {
    printStatus("basladi", job);
    job->state = JOB_RUNNING;
    vTaskResume(job->taskHandle);

    while (job->remainingTime > 0) {
        vTaskDelay(pdMS_TO_TICKS(1000));
        simTime++;
        job->remainingTime--;

        if (job->remainingTime > 0) {
            printStatus("yurutuluyor", job);
        }
        else {
            vTaskDelete(job->taskHandle);
            job->taskHandle = NULL;
            job->state = JOB_TERMINATED;
            printStatus("sonlandi", job);
            completedCount++;
        }

        checkArrivals();
        checkTimeouts();
    }
}

// 1, 2, 3 onceliklerindeki kuyruklara ait isleri calistiran mantik
static void runUserJob(Job* job) {
    printStatus("basladi", job);
    job->state = JOB_RUNNING;
    vTaskResume(job->taskHandle);

    vTaskDelay(pdMS_TO_TICKS(1000));
    simTime++;
    job->remainingTime--;

    vTaskSuspend(job->taskHandle);

    if (job->remainingTime <= 0) {
        vTaskDelete(job->taskHandle);
        job->taskHandle = NULL;
        job->state = JOB_TERMINATED;
        printStatus("sonlandi", job);
        completedCount++;
    }
    else {
        if (job->priority < PRIORITY_USER_LOW) job->priority++;
        job->state = JOB_READY;
        job->waitStartTime = simTime;
        printStatus("askida", job);
        enqueue(&queues[job->priority], job);
    }

    checkArrivals();
    checkTimeouts();
}

// Scheduler'i baslatmadan once kuyruklari hazirla
void schedulerInit(Job* loadedJobs, int jc) {
    jobs = loadedJobs;
    jobCount = jc;
    completedCount = 0;
    simTime = 0;

    for (int i = 0; i < 4; i++) {
        initQueue(&queues[i], jobCount);
    }
}

// Scheduler kaynaklarini temizle
void schedulerCleanup(void) {
    for (int i = 0; i < 4; i++) {
        freeQueue(&queues[i]);
    }
    free(jobs);
    jobs = NULL;
}

// Ana scheduler task'i
void vSchedulerTask(void* pvParameters) {
    while (completedCount < jobCount) {
        checkArrivals();
        checkTimeouts();

        // 0 oncelikli kuyruga bak
        if (queues[0].size > 0) {
            Job* job = dequeue(&queues[0]);
            if (job && job->state == JOB_READY) {
                runRTJob(job);
            }
            continue;
        }

        // 1, 2, 3 oncelikli kuyruklara bak
        Job* job = NULL;
        for (int p = 1; p <= 3; p++) {
            if (queues[p].size > 0) {
                job = dequeue(&queues[p]);
                if (job && job->state == JOB_READY) {
                    runUserJob(job);
                }
                break;
            }
        }

        // Kuyruklar bos
        if (job == NULL) {
            vTaskDelay(pdMS_TO_TICKS(1000));
            simTime++;
        }
    }

    vTaskEndScheduler();
}

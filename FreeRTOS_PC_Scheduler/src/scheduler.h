#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "FreeRTOS.h"
#include "task.h"

#define PRIORITY_REALTIME   0
#define PRIORITY_USER_HIGH  1
#define PRIORITY_USER_MED   2
#define PRIORITY_USER_LOW   3

// Tipki derste islenen proses durum diyagrami gibi...
typedef enum {
    JOB_NEW, // Henuz varis zamani gelmedi
    JOB_READY, // Kuyrukta bekliyor
    JOB_RUNNING, // Calisiyor
    JOB_TERMINATED  // Tamamlandi veya zaman asimi
} JobState;

typedef struct {
    int id;
    int arrivalTime;
    int priority;
    int burstTime;
    int remainingTime;
    int waitStartTime; // Beklemeye basladigi zaman (timeout icin)
    JobState state;
    TaskHandle_t taskHandle;
    const char* color;
} Job;

typedef struct {
    Job** items;
    int head;
    int tail;
    int size;
    int capacity;
} JobQueue;

// Job yukleme
int loadJobs(const char* filename, Job** jobs);

// Kuyruk islemleri
void initQueue(JobQueue* q, int capacity);
void freeQueue(JobQueue* q);
void enqueue(JobQueue* q, Job* job);
Job* dequeue(JobQueue* q);

// Scheduler islemleri
void schedulerInit(Job* loadedJobs, int jobCount);
void schedulerCleanup(void);
void vSchedulerTask(void* pvParameters);

// Genel job task fonksiyonu (tasks.c)
// Odev dokumanindaki proje yapisina sadik kalmak adina tasks.c icerisinde
void vJobTask(void* pvParameters);

#endif

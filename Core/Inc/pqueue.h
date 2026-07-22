#ifndef PQUEUE_H
#define PQUEUE_H

#include <stdbool.h>
#include <stdint.h>

#define MAX_QUEUE_SIZE 64


typedef struct Data{
    uint8_t priority;
    uint16_t cmd;
} Data;

struct PriorityQueue{
    Data queueArr[MAX_QUEUE_SIZE];
    uint8_t index;
};

typedef struct PriorityQueue PriorityQueue_t;


void pqueInit(PriorityQueue* qu);
uint8_t pqueEnqueue(PriorityQueue* qu, Data* data);
Data pqueDequeue(PriorityQueue* qu);
Data pquePeek(PriorityQueue* qu);
bool pqueIsEmpty(PriorityQueue* qu);


#endif
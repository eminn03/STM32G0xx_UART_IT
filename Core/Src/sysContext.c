#include "../Inc/sysContext.h"


static PriorityQueue_t taskQueue;


void sysContextInit(){

    pqueInit(&taskQueue);
}


PriorityQueue_t* sysContextGetTaskQueue(){

    return &taskQueue;
}

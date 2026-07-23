#include "../Inc/taskMgr.h"
#include "../Inc/dataDefinitons.h"


static PriorityQueue_t* p_taskQueue;
static parsedData_t activeTask;


void taskMgrInit(PriorityQueue_t *taskQueue){

    p_taskQueue = taskQueue;

    activeTask.cmd = 0x0000;
    activeTask.priority = 0x00;
}

void taskMgr(){

    if(p_taskQueue->index > 0)
        if(activeTask.cmd == 0x0000 || activeTask.priority < pquePeek(p_taskQueue).priority)
            activeTask = pqueDequeue(p_taskQueue);

    switch (activeTask.cmd) {

        case 0x0000:
            break;
    
    }
}

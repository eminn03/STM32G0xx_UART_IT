#include "../Inc/taskMgr.h"
#include "../Inc/dataDefinitons.h"
#include "../Inc/ledHandler.h"
#include "../Inc/restartHandler.h"


static PriorityQueue_t* p_taskQueue;
static parsedData_t activeTask;


void taskMgrInit(PriorityQueue_t *taskQueue){

    p_taskQueue = taskQueue;

    activeTask.cmd = 0x0000;
    activeTask.priority = 0x00;
}

void taskMgr(){

    if(!pqueIsEmpty(p_taskQueue)){

        if(pquePeek(p_taskQueue).priority > activeTask.priority || activeTask.cmd == 0x0000){

            ledReset();
            activeTask = pqueDequeue(p_taskQueue);
        }
    }

    switch (activeTask.cmd) {

        case 0x1000:
            restartDevice();
            break;

        case 0x1001:
            if(!ledBlink(3, 500))
                activeTask.cmd = 0x0000;
            break;

        case 0x1002:
            if(!ledBlink(5, 1000))
                activeTask.cmd = 0x0000;
            break;

        case 0x1003:
            if(!ledBlink(7, 2000))
                activeTask.cmd = 0x0000;
            break;
        
        case 0x1007:
            ledON();
            activeTask.cmd = 0x0000;
            break;
    
        case 0x1008:
            ledOFF();
            activeTask.cmd = 0x0000;
            break;
    }
}

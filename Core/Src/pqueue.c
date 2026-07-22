#include "../Inc/pqueue.h"


static int8_t pqueSlide(Data* arr, uint8_t target, uint8_t end);


void pqueInit(PriorityQueue* qu){
    qu->index = 0;
}

uint8_t pqueEnqueue(PriorityQueue* qu, Data* data){

	if(qu->index >= MAX_QUEUE_SIZE)
		return 0;

    for(int i = qu->index - 1; i >= -1; i--){
        if(i == -1 ||qu->queueArr[i].priority < data->priority){
            pqueSlide(qu->queueArr, i+1, qu->index - 1);
            qu->queueArr[i+1] = *data;
            qu->index++;
            return i+1;
        }
    }

    return 0;
}

Data pqueDequeue(PriorityQueue* qu){

    if(pqueIsEmpty(qu))
        return (Data){0, 0};

    qu->index--;
    return qu->queueArr[qu->index];
}

Data pquePeek(PriorityQueue* qu){

	if(pqueIsEmpty(qu))
		return (Data){0, 0};

	return qu->queueArr[qu->index - 1];
}

bool pqueIsEmpty(PriorityQueue* qu){
	return qu->index <= 0;
}


static int8_t pqueSlide(Data* arr, uint8_t target, uint8_t end){

    if(end > MAX_QUEUE_SIZE - 2)
        return -1;

    if(target > end)
        return 0;

    for(int i = end; i >= target; i--)
        arr[i+1] = arr[i];

    return 0;
}


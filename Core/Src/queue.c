#include "../Inc/queue.h"


static int8_t queSlide(Data* arr, uint8_t target, uint8_t end);


void pqueInit(Queue_t* qu){
    qu->index = 0;
}

int8_t queEnqueue(Queue_t* qu, Data* data){

	if(qu->index >= MAX_QUEUE_SIZE)
		return -1;

    queSlide(qu->queueArr, 0, )

    return 0;
}

Data queDequeue(Queue_t* qu){

    if(queIsEmpty(qu))
        return (Data){0, 0};

    qu->index--;
    return qu->queueArr[qu->index];
}

Data quePeek(Queue_t* qu){

	if(queIsEmpty(qu))
		return (Data){0, 0};

	return qu->queueArr[qu->index - 1];
}

bool queIsEmpty(Queue_t* qu){
	return qu->index <= 0;
}


static int8_t queSlide(Data* arr, uint8_t target, uint8_t end){

    if(end > MAX_QUEUE_SIZE - 2)
        return -1;

    if(target > end)
        return 0;

    for(int i = end; i >= target; i--)
        arr[i+1] = arr[i];

    return 0;
}


#ifndef DATA_DEFINITIONS_H
#define DATA_DEFINITIONS_H

#include <stdint.h>

#define BUFFER_SIZE 9

#define DATA_STRT 0x02
#define DATA_END 0x03
#define DATA_DEV_ADDR 0x10


typedef enum{

    DATA_IDX_STRT = 0,
    DATA_IDX_LEN = 1,
    DATA_IDX_DEV_ADDR = 2,
    DATA_IDX_PRIO = 3,
    DATA_IDX_CMD_MS = 4,
    DATA_IDX_CMD_LS = 5,
    DATA_IDX_CRC_MS = 6,
    DATA_IDX_CRC_LS = 7,
    DATA_IDX_END = 8

}DATA_INDEX_t;


typedef struct{
    uint8_t priority;
    uint16_t cmd;
} parsedData_t;

typedef struct{
    uint8_t value[BUFFER_SIZE];
    uint8_t len;
} rawData_t;


#endif

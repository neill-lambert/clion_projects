#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>

// The hidden definition of our circular buffer structure
struct circular_buf_t {
    uint32_t * const buffer;
    size_t head;
    size_t tail;
    size_t max; //of the buffer
    bool full;
};
typedef struct circular_buf_t circular_buf_t;
#define BUFFER_SIZE 10
#define CIRC_BBUF_DEF2(x,y)                \
uint32_t x##_data_space[y] = {0};            \
circular_buf_t x = {                     \
.buffer = x##_data_space,         \
.head = 0,                        \
.tail = 0,                        \
.max = y                       \
}

struct circular_buf_other {
    size_t head;
    size_t tail;
    size_t max; //of the buffer
    bool full;
    uint32_t *  buffer;

};
typedef struct circular_buf_other circular_buf_other;

#define CIRC_BBUF_DEF(x,y)                \
uint32_t x##_data_space[y] = {0};            \
circular_buf_other x = {                     \
.buffer = x##_data_space,         \
.head = 0,                        \
.tail = 0,                        \
.max = y                       \
}

struct circular_buf_other_flex {
    size_t head;
    size_t tail;
    size_t max; //of the buffer
    bool full;
    uint32_t * const buffer;

};
typedef struct circular_buf_other_flex circular_buf_other_flex;

#define CIRC_BBUF_DEF3(x,y,z)                \
uint32_t x##_data_space[y] = {0};            \
circular_buf_other_flex x = {                     \
.buffer = x##_data_space,         \
.head = 0,                        \
.tail = 0,                        \
.max = z                       \
}

void printEntireBuffer(circular_buf_t const * me);
void printHead(circular_buf_t const * me);
void circular_buf_put(circular_buf_t *me, uint32_t data);
circular_buf_t * circular_buf_init(circular_buf_t * me);
circular_buf_other_flex * circular_buf_init2(circular_buf_other_flex * me);
void circular_buf_put2(circular_buf_other_flex *me, uint32_t data);
void printHead2(circular_buf_other_flex const * me);
void printEntireBuffer2(circular_buf_other_flex const * me);

/////////////////////////////////////////////

int main(void) {
    CIRC_BBUF_DEF2(me, BUFFER_SIZE);
    circular_buf_t * p_Me = &me;
    circular_buf_init(p_Me);

    for (int i = 0; i < p_Me->max; i++) {
        circular_buf_put(p_Me, i);
    }
   // printEntireBuffer(p_Me);

    CIRC_BBUF_DEF3(me2, BUFFER_SIZE, 3);
    circular_buf_other_flex * p_Me2 = &me2;
    circular_buf_init2(p_Me2);
    for (int i = 0; i < p_Me2->max; i++) {
        circular_buf_put2(p_Me2, i);
    }
    printEntireBuffer2(p_Me2);

    p_Me2->max = 5;
    //
    // for (int i = 0; i < p_Me2->max; i++) {
    //     circular_buf_put2(p_Me2, i);
    // }
    //
    // // circular_buf_put2(p_Me2,10);
    // // circular_buf_put2(p_Me2,11);
    // // circular_buf_put2(p_Me2,12);
    //
    //
    printEntireBuffer2(p_Me2);

    return 0;
}

void printHead(circular_buf_t const * me) {
    printf("head: %lu\n", me->head);
}

void printEntireBuffer(circular_buf_t const * me) {
    for (int i=0;i<me->max;i++) {
        const uint32_t data = me->buffer[(me->head+i) % me->max];
        printf("entire: %d \n", data);
    }
}

void circular_buf_put(circular_buf_t *me, const uint32_t data)
{
    me->buffer[me->head] = data;
    //advance pointer
    me->head = (me->head + 1) % me->max;
}

circular_buf_t * circular_buf_init(circular_buf_t * me)
{
    assert(me->buffer);
    me->head = 0;
    me->tail = 0;
    return me;
}

circular_buf_other_flex * circular_buf_init2(circular_buf_other_flex * me)
{
    assert(me->buffer);
    me->head = 0;
    me->tail = 0;
    return me;
}

void printHead2(circular_buf_other_flex const * me) {
    printf("head: %lu\n", me->head);
}

void printEntireBuffer2(circular_buf_other_flex const * me) {
    for (int i=0;i<me->max;i++) {
        const uint32_t data = me->buffer[(me->head+i) % me->max];
        printf("entire: %d \n", data);
    }
}

void circular_buf_put2(circular_buf_other_flex *me, const uint32_t data)
{
    me->buffer[me->head] = data;
    //advance pointer
    me->head = (me->head + 1) % me->max;
}
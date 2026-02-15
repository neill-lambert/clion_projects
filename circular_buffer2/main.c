#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>

#define EXAMPLE_BUFFER_SIZE 1000

int min = 0;
int max = 250;

// The hidden definition of our circular buffer structure
struct circular_buf_t {
    uint8_t *  buffer;
    size_t head;
    size_t tail;
    size_t max; //of the buffer
    bool full;
};


// Opaque circular buffer structure
typedef struct circular_buf_t circular_buf_t;

// Handle type, the way users interact with the API
typedef circular_buf_t* cbuf_handle_t;

/// Pass in a storage buffer and size
/// Returns a circular buffer handle
cbuf_handle_t circular_buf_init(uint8_t* buffer, size_t size);

/// Free a circular buffer structure.
/// Does not free data buffer; owner is responsible for that
void circular_buf_free(cbuf_handle_t me);

/// Reset the circular buffer to empty, head == tail
void circular_buf_reset(cbuf_handle_t me);

/// Put version 1 continues to add data if the buffer is full
/// Old data is overwritten
void circular_buf_put(cbuf_handle_t me, uint8_t data);

/// Put Version 2 rejects new data if the buffer is full
/// Returns 0 on success, -1 if buffer is full
int circular_buf_put2(cbuf_handle_t me, uint8_t data);

int circular_buf_put3(circular_buf_t * me, uint8_t data);

/// Retrieve a value from the buffer
/// Returns 0 on success, -1 if the buffer is empty
int circular_buf_get(cbuf_handle_t me, uint8_t * data);

int circular_buf_get2(circular_buf_t * me, uint8_t * data);

/// Returns true if the buffer is empty
bool circular_buf_empty(cbuf_handle_t me);

/// Returns true if the buffer is full
bool circular_buf_full(cbuf_handle_t me);

/// Returns the maximum capacity of the buffer
size_t circular_buf_capacity(cbuf_handle_t me);

/// Returns the current number of elements in the buffer
size_t circular_buf_size(cbuf_handle_t me);

static void retreat_pointer(cbuf_handle_t me);

static void advance_pointer(cbuf_handle_t me);

void printEntireBuffer(circular_buf_t * me);
/////////////////////////////////////////////

int main(void) {

    uint8_t * buffer  = malloc(EXAMPLE_BUFFER_SIZE * sizeof(uint8_t));
    uint8_t * buffer2 = malloc(EXAMPLE_BUFFER_SIZE * sizeof(uint8_t));
    uint8_t * Value1 = malloc(sizeof(uint8_t));

    cbuf_handle_t me = circular_buf_init(buffer,
    EXAMPLE_BUFFER_SIZE);

    bool full = circular_buf_full(me);
    bool empty = circular_buf_empty(me);
    circular_buf_reset(me);

    printf("Current buffer size: %zu\n", circular_buf_size(me));

    // circular_buf_put(me, 23);
    // circular_buf_put(me, 45);
    // circular_buf_put(me, 21);
    // circular_buf_put(me, 13);
    // circular_buf_put(me, 214);
    // circular_buf_put3(me, 47);
    // circular_buf_put3(me, 47);
    // circular_buf_put3(me, 47);
    // Loop that will print the count random numbers
    for (int i = 0; i < EXAMPLE_BUFFER_SIZE; i++)
        {
        // Find the random number in the range [min, max]
        circular_buf_put3(me, rand() % (max - min + 1) + min);
        }

    printf("Current buffer size: %zu\n", circular_buf_size(me));
    //printf("me->buffer = %d", *me->buffer);

    printEntireBuffer(me);
    uint8_t val =  circular_buf_get(me, Value1);
    circular_buf_get(me, Value1);
    circular_buf_get(me, Value1);
    circular_buf_get(me, Value1);
    printf("%d\n",*Value1);
     val =  circular_buf_get(me, buffer2);
    printf("%d\n",*buffer2);
     val =  circular_buf_get(me, buffer2);
    printf("%d\n",*buffer2);
    //retreat_pointer(me);

    val =  circular_buf_get(me, buffer2);
    printf("%d\n",*buffer2);


    val =  circular_buf_get(me, buffer2);
    printf("%d\n",val);
    printf("Hello, World!\n");

    circular_buf_free(me);

    free (buffer);
    free (Value1);
    free (buffer2);

    return 0;
}


cbuf_handle_t circular_buf_init(uint8_t* buffer, size_t size)
{
    assert(buffer && size);

    cbuf_handle_t cbuf = malloc(sizeof(circular_buf_t));
    assert(cbuf);

    cbuf->buffer = buffer;
    cbuf->max = size;
    circular_buf_reset(cbuf);

    assert(circular_buf_empty(cbuf));

    return cbuf;
}

void circular_buf_reset(cbuf_handle_t me)
{
    assert(me);

    me->head = 0;
    me->tail = 0;
    me->full = false;
}

void circular_buf_free(cbuf_handle_t me)
{
    assert(me);
    free(me);
}

bool circular_buf_empty(circular_buf_t* me)
{
    // We define empty as head == tail
    return (me->head == me->tail);
}

size_t circular_buf_capacity(cbuf_handle_t me)
{
    assert(me);

    return me->max;
}

size_t circular_buf_size(cbuf_handle_t me)
{
    assert(me);

    size_t size = me->max;

    if(!me->full)
    {
        if(me->head >= me->tail)
        {
            size = (me->head - me->tail);
        }
        else
        {
            size = (me->max + me->head - me->tail);
        }
    }

    return size;
}

static void advance_pointer(cbuf_handle_t me)
{
    assert(me);

    if(me->full)
    {
        if (++(me->tail) == me->max)
        {
            me->tail = 0;
        }
    }

    if (++(me->head) == me->max)
    {
        me->head = 0;
    }
    me->full = (me->head == me->tail);
}

static void retreat_pointer(cbuf_handle_t me)
{
    assert(me);

    me->full = false;
    if (++(me->tail) == me->max)
    {
        me->tail = 0;
    }
}


bool circular_buf_full(circular_buf_t* me)
{

    // We need to handle the wraparound case
    size_t head = me->head + 1;
    if(head == me->max)
    {
        head = 0;
    }

    return head == me->tail;
}


int circular_buf_get(cbuf_handle_t me, uint8_t * data)
{
    assert(me && data && me->buffer);

    int r = -1;

    if(!circular_buf_empty(me))
    {
        *data = me->buffer[me->tail];
        retreat_pointer(me);

        r = 0;
    }

    return r;
}

int circular_buf_get2(circular_buf_t * me, uint8_t * data)
{
    int r = -1;

    if(me && data && !circular_buf_empty(me))
    {
        *data = me->buffer[me->tail];
        me->tail = (me->tail + 1) % me->max;

        r = 0;
    }

    return r;
}

void circular_buf_put(cbuf_handle_t me, uint8_t data)
{
    assert(me && me->buffer);

    me->buffer[me->head] = data;

    advance_pointer(me);
}

int circular_buf_put2(cbuf_handle_t me, uint8_t data)
{
    int r = -1;

    assert(me && me->buffer);

    if(!circular_buf_full(me))
    {
        me->buffer[me->head] = data;
        advance_pointer(me);
        r = 0;
    }

    return r;
}

int circular_buf_put3(circular_buf_t * me, uint8_t data)
{
    int r = -1;

    if(me && !circular_buf_full(me))
    {
        me->buffer[me->head] = data;
        me->head = (me->head + 1) % me->max;

        r = 0;
    }

    return r;
}

void printEntireBuffer(cbuf_handle_t me)
{
    uint8_t data = me->buffer[me->tail];
    printf("print entire: %d \n", data);
     data = me->buffer[me->tail+1];
    printf("print entire: %d \n", data);
     data = me->buffer[me->tail+2];
    printf("print entire: %d \n", data);

   // me->buffer[me->tail];
   for(int i = 0; i < EXAMPLE_BUFFER_SIZE; i++)
       {
       data = me->buffer[me->tail+i];
       printf("entire: %d \n", data);
   }
}
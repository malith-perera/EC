#ifndef _EC_QUEUE_H_
#define _EC_QUEUE_H_

#include <string.h>
#include <assert.h>

#include "ec_var.h"
#include "ec_memory.h"
#include "ec_macro.h"


#define for_queue(ec_queue, ec_var)\
    for(ec_queue->queue_var = ec_queue->first,\
	    ec_var = ec_queue->queue_var != NULL ? ec_queue->queue_var->var: NULL;\
        ec_queue->queue_var != NULL;\
        ec_queue->queue_var = ec_queue->queue_var != NULL ? ec_queue->queue_var->next: NULL,\
	    ec_var = ec_queue->queue_var != NULL ? ec_queue->queue_var->var: NULL)


#define EC_QUEUE_VAR_FREE_FUNCTION(TYPE)    EC_CONCAT3(Free_, TYPE, _QueueVar)
#define EC_QUEUE_FREE_FUNCTION(TYPE)        EC_CONCAT3(Free_, TYPE, _Queue)
#define EC_QUEUE_NEW_FUNCTION(TYPE)         EC_CONCAT3(New_, TYPE, _Queue)
#define EC_QUEUE_NEW_VAR_FUNCTION(TYPE)     EC_CONCAT3(New_, TYPE, _QueueVar)
#define EC_QUEUE_COPY_FUNCTION(TYPE)        EC_CONCAT3(Copy_, TYPE, _Queue)

#define EC_QUEUE_DROP_FUNCTION(TYPE)        EC_CONCAT2(Drop_, TYPE)
#define EC_QUEUE_ENQUEUE_FUNCTION(TYPE)     EC_CONCAT2(Enqueue_, TYPE)
#define EC_QUEUE_DEQUEUE_FUNCTION(TYPE)     EC_CONCAT2(Dequeue_, TYPE)


/* Structure macros */
// defined in ec_memory.h
#define EC_QUEUE_STRUCT(TYPE)               EC_CONCAT2(TYPE, Queue)
#define EC_QUEUE_VAR_STRUCT(TYPE)           EC_CONCAT2(TYPE, QueueVar)


/*-----------------------------*/
/* Function & prototype macros */
/*-----------------------------*/


#define EC_QUEUE_VAR_FREE_H(TYPE)\
    void \
    EC_QUEUE_VAR_FREE_FUNCTION(TYPE)\
    (\
        EC_QUEUE_STRUCT(TYPE) *queue\
    )

#define EC_QUEUE_VAR_FREE_C(TYPE)\
    EC_QUEUE_VAR_FREE_H(TYPE)\
    {\
        EC_QUEUE_VAR_STRUCT(TYPE) *temp = NULL;\
\
        if (queue->first != NULL)\
        {\
            temp = queue->first;\
            if (queue->first->next != NULL)                     /* not the last one */\
            {\
                queue->first = queue->first->next;\
            }\
            else                                                /* last one */\
            {\
                queue = NULL;\
                queue->first = NULL;\
                queue->last = NULL;\
            }\
\
            free (temp);\
        }\
    }


#define EC_QUEUE_FREE_H(TYPE)\
    void \
    EC_QUEUE_FREE_FUNCTION(TYPE) \
    (\
        void *var\
    )

#define EC_QUEUE_FREE_C(TYPE)\
    EC_QUEUE_FREE_H(TYPE)\
    {\
    }


#define EC_QUEUE_NEW_H(TYPE)\
    EC_QUEUE_STRUCT(TYPE) *\
    EC_QUEUE_NEW_FUNCTION(TYPE)\
    (\
        void\
    )

#define EC_QUEUE_NEW_C(TYPE)\
    EC_QUEUE_NEW_H(TYPE)\
    {\
        EC_VAR_CREATE(EC_QUEUE_STRUCT(TYPE), new_queue, __LINE__);          /* TYPE *var is in this macro in ec_var.h*/\
        new_queue->first = NULL;\
        new_queue->last = NULL;\
        new_queue->var = NULL;\
        new_queue->queue_var = NULL;\
\
        return new_queue;\
    }

#define EC_QUEUE_NEW_VAR_H(TYPE)\
    EC_QUEUE_VAR_STRUCT (TYPE) *\
    EC_QUEUE_NEW_VAR_FUNCTION(TYPE)\
    (\
        EC_QUEUE_STRUCT(TYPE) *queue\
    )

/* New Queue Variable Function */

/* Queue Functions */


// Enqueue

#define EC_QUEUE_ENQUEUE_H(TYPE)\
    void \
    EC_QUEUE_ENQUEUE_FUNCTION(TYPE)\
    (\
        EC_QUEUE_STRUCT(TYPE)   *queue,\
        TYPE                    *var\
    )

#define EC_QUEUE_ENQUEUE_C(TYPE)\
    EC_QUEUE_ENQUEUE_H(TYPE)\
    {\
        EC_VAR_CREATE(EC_QUEUE_VAR_STRUCT(TYPE), queue_var, __LINE__);\
        queue_var->var = var;\
\
        if (queue->first != NULL)\
        {\
            queue->last->next = queue_var;\
            queue->last = queue_var;\
        }\
        else                                        /* no vars in queue */\
        {\
            queue->first = queue_var;\
            queue->last = queue_var;\
        }\
    }

// Dequeue
 
#define EC_QUEUE_DEQUEUE_H(TYPE)\
    EC_QUEUE_VAR_STRUCT(TYPE) *\
    EC_QUEUE_DEQUEUE_FUNCTION(TYPE)\
    (\
        EC_QUEUE_STRUCT(TYPE) *queue\
    )

#define EC_QUEUE_DEQUEUE_C(TYPE)\
    EC_QUEUE_DEQUEUE_H(TYPE)\
    {\
        EC_QUEUE_VAR_STRUCT(TYPE) *queued_var = NULL;\
\
        if (queue->first != NULL)\
        {\
            queued_var = queue->first;\
            queue->first = queue->first->next;\
            if (queue->first == NULL) queue->last = NULL;\
\
            return queued_var;\
            /* should do something to free var after use */\
        }\
        else\
        {\
            return NULL;\
        }\
    }


// Copy queue

#define EC_QUEUE_COPY_H(TYPE)\
    EC_QUEUE_STRUCT(TYPE) *\
    EC_QUEUE_COPY_FUNCTION(TYPE)\
    (\
        EC_QUEUE_STRUCT(TYPE) *queue\
    )

#define EC_QUEUE_COPY_C(TYPE)\
    EC_QUEUE_COPY_H(TYPE)\
    {\
        EC_QUEUE_STRUCT(TYPE) *queue_copy = EC_QUEUE_NEW_FUNCTION(TYPE)();\
\
        TYPE *ec_var;\
        for_queue(queue, ec_var)\
        {\
            EC_QUEUE_ENQUEUE_FUNCTION(TYPE)(queue_copy, ec_var);\
        }\
\
        return queue_copy;\
    }


#define EC_QUEUE_H(TYPE)\
    typedef struct EC_QUEUE_VAR_STRUCT(TYPE)\
    {\
        TYPE                             *var;\
        struct EC_QUEUE_VAR_STRUCT(TYPE) *next;\
    } EC_QUEUE_VAR_STRUCT(TYPE);\
\
    typedef struct EC_QUEUE_STRUCT(TYPE)\
    {\
        EC_QUEUE_VAR_STRUCT(TYPE)   *first;\
        EC_QUEUE_VAR_STRUCT(TYPE)   *last;\
        TYPE                        *var;\
        EC_QUEUE_VAR_STRUCT(TYPE)   *queue_var;\
    } EC_QUEUE_STRUCT(TYPE);\
\
    EC_QUEUE_FREE_H(TYPE);\
    EC_QUEUE_NEW_H(TYPE);\
    EC_QUEUE_NEW_VAR_H(TYPE);\
    EC_QUEUE_ENQUEUE_H(TYPE);\
    EC_QUEUE_DEQUEUE_H(TYPE);\
    EC_QUEUE_COPY_H(TYPE);


#define EC_QUEUE_C(TYPE)\
    EC_QUEUE_VAR_FREE_C(TYPE)\
    EC_QUEUE_FREE_C(TYPE)\
    EC_QUEUE_NEW_C(TYPE)\
    EC_QUEUE_ENQUEUE_C(TYPE)\
    EC_QUEUE_DEQUEUE_C(TYPE)\
    EC_QUEUE_COPY_C(TYPE)


#define EC_QUEUE(TYPE)\
	EC_QUEUE_H(TYPE)\
	EC_QUEUE_C(TYPE)


// Function prototypes of ec_queue.c file

void
fixed_enqueue(int *arr, int size, int *start, int *count, int value);

int
fixed_dequeue(int *arr, int size, int *start, int *count);

#endif // _EC_QUEUE_H_

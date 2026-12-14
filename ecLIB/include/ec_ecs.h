 /**
 * @file ec_ecs.h
 * @brief All aout ECS
 * @author Malith Perera 
 * @date 2026-12-9
 * @copyright (c) 2022 Malith Perera
 * @license MIT License
 */

#ifndef EC_ECS_H
#define EC_ECS_H

#include "ec_queue.h"
#include "ec_type.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Component
typedef struct SparseSet {
    int *sparse;
    int *dense;
    int  capacity;
    int  count; // active component count
} SparseSet;

void init_component(SparseSet* set);
void sparse_set_add(SparseSet* set, int entity_id);
void sparse_set_remove(SparseSet* set, int entity_id);
int  sparse_get_index(SparseSet* set, int entity_id);

// EcEntCom
typedef struct EcEntCom {
    uint32_t entity_id;
    uint32_t component_id;
} EcEntCom;

EC_QUEUE_H(EcEntCom)

// ADD_COMPONENT

#define EC_ADD_COMPONENT_H(TYPE)\
void EC_FUNCTION_NAME(Add, TYPE)\
(\
    int entity_id\
)

#define EC_ADD_COMPONENT_C(TYPE)\
EC_ADD_COMPONENT_H(TYPE)\
{\
    newCount##TYPE++;\
}

// SET_COMPONENT

#define EC_SET_COMPONENT_H(TYPE)\
void EC_FUNCTION_NAME(Set, TYPE)\
(\
    int entity_id,\
    TYPE component_values\
)

#define EC_SET_COMPONENT_C(TYPE)\
EC_SET_COMPONENT_H(TYPE)\
{\
    int index = sparse_get_index(&set##TYPE, entity_id);\
    memcpy(&component##TYPE[index], &component_values, sizeof(TYPE));\
}


// GET_COMPONENT

#define EC_GET_COMPONENT_H(TYPE)\
TYPE* EC_FUNCTION_NAME(Get, TYPE)\
(\
    int entity_id\
)

#define EC_GET_COMPONENT_C(TYPE)\
EC_GET_COMPONENT_H(TYPE)\
{\
    int index = set##TYPE.sparse[entity_id];\
    if (index >= set##TYPE.count){\
        return NULL;\
    }\
    return &component##TYPE[index];\
}

// ALLOC_COMPONENT

#define EC_ALLOC_COMPONENT_H(TYPE)\
void EC_FUNCTION_NAME(Alloc, TYPE)()

#define EC_ALLOC_COMPONENT_C(TYPE)\
EC_ALLOC_COMPONENT_H(TYPE)\
{\
    if(newCount##TYPE != 0)\
    {\
        count##TYPE += newCount##TYPE;\
        TYPE* newArrayComponent = realloc(component##TYPE, (count##TYPE) * sizeof(TYPE));\
        TYPE* newArraySparse = realloc(set##TYPE.sparse, (count##TYPE) * sizeof(TYPE));\
        TYPE* newArrayDense = realloc(set##TYPE.dense, (count##TYPE) * sizeof(TYPE));\
\
        if(newArrayComponent != NULL)\
        {\
            component##TYPE = newArrayComponent;\
            newCount##TYPE = 0;\
        }\
        else\
        {\
            printf("Cannot allocate component memory in ecs\n");\
            count##TYPE -= newCount##TYPE;\
        }\
        printf("%u\n", count##TYPE);\
    }\
}


#define Alloc_Component(TYPE) Alloc##_##TYPE();


#define EC_FREE_COMPONENT_H(TYPE) \
void EC_FUNCTION_NAME(Free, TYPE)()

#define EC_FREE_COMPONENT_C(TYPE) \
EC_FREE_COMPONENT_H(TYPE)\
{\
    free(set##TYPE.sparse);\
    free(set##TYPE.dense);\
    free(component##TYPE);\
}


#define EC_COUNT_COMPONENT_H(TYPE)\
int EC_FUNCTION_NAME(Count, TYPE)()

#define EC_COUNT_COMPONENT_C(TYPE)\
EC_COUNT_COMPONENT_H(TYPE)\
{\
    return count##TYPE;\
}

#define EC_COMPONENT_H(TYPE)\
EC_ALLOC_COMPONENT_H(TYPE);\
EC_SET_COMPONENT_H(TYPE);\
EC_ADD_COMPONENT_H(TYPE);\
EC_GET_COMPONENT_H(TYPE);\
EC_FREE_COMPONENT_H(TYPE);\
EC_COUNT_COMPONENT_H(TYPE);

#define EC_COMPONENT_C(TYPE)\
static SparseSet        set##TYPE = {0};\
static TYPE             *component##TYPE = NULL;\
static UInt32           count##TYPE = 0;\
static int              newCount##TYPE = 0; /* should be an int for a minus value */\
static EcEntComQueue    newEntCom##TYPE = {0};\
\
EC_ALLOC_COMPONENT_C(TYPE)\
EC_SET_COMPONENT_C(TYPE)\
EC_ADD_COMPONENT_C(TYPE)\
EC_GET_COMPONENT_C(TYPE)\
EC_FREE_COMPONENT_C(TYPE)\
EC_COUNT_COMPONENT_C(TYPE)

#endif // EC_ECS_H

#ifndef EC_ECS
#define EC_ECS

#include "ec.h"
#include <stdlib.h>
#include <stdint.h>

#define EC_FUNCTION_NAME(PRE, TYPE) PRE##_##TYPE

// Entity

/*
typedef struct Entity {
} Entity;
*/

typedef uint32_t EcEntity;

EcEntity EC_Entity();

// Component
typedef struct {
    int* sparse;
    int* dense;
    int capacity;
    int count; // active components count
} SparseSet;


void init_component(SparseSet* set, int capacity);
void sparse_set_add(SparseSet* set, int entity_id);
void sparse_set_remove(SparseSet* set, int entity_id);
int sparse_get_index(SparseSet* set, int entity_id);

#define Init_Component(TYPE, size)\
if(components##TYPE != NULL) {\
    init_component(&set##TYPE, size);\
} \
else {\
    set##TYPE.count = 0;\
    set##TYPE.capacity = size;\
    set##TYPE.sparse = malloc(size * sizeof(int));\
    set##TYPE.dense = malloc(size * sizeof(int));\
}

#define EC_REGISTER_COMPONENT_H(TYPE)\
void EC_FUNCTION_NAME(Register, TYPE)\
(\
    int entity_id\
)

#define EC_REGISTER_COMPONENT_C(TYPE)\
EC_REGISTER_COMPONENT_H(TYPE)\
{\
    sparse_set_add(&set##TYPE, entity_id);\
    count##TYPE++;\
}

#define EC_ALLOC_COMPONENT_H(TYPE)\
void EC_FUNCTION_NAME(Alloc, TYPE)()

#define EC_ALLOC_COMPONENT_C(TYPE)\
EC_ALLOC_COMPONENT_H(TYPE)\
{\
    TYPE* newArrayComponent = realloc(components##TYPE, (count##TYPE) * sizeof(TYPE));\
    if(newArrayComponent != NULL) {components##TYPE = newArrayComponent;}\
}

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
    memcpy(&components##TYPE[index], &component_values, sizeof(TYPE));\
}

#define EC_ADD_COMPONENT_H(TYPE)\
void EC_FUNCTION_NAME(Add, TYPE)\
(\
    int entity_id,\
    TYPE component_values\
)

#define EC_ADD_COMPONENT_C(TYPE)\
EC_ADD_COMPONENT_H(TYPE)\
{\
    Init_Component(TYPE, 1024);\
    EC_FUNCTION_NAME(Register, TYPE)(entity_id);\
    EC_FUNCTION_NAME(Alloc, TYPE)();\
    EC_FUNCTION_NAME(Set, TYPE)(entity_id, component_values);\
}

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
    return &components##TYPE[index];\
}

#define EC_FREE_COMPONENT_H(TYPE) \
void EC_FUNCTION_NAME(Free, TYPE)()

#define EC_FREE_COMPONENT_C(TYPE) \
EC_FREE_COMPONENT_H(TYPE)\
{\
    free(set##TYPE.sparse);\
    free(set##TYPE.dense);\
    free(components##TYPE);\
}


#define EC_COMPONENT_H(TYPE)\
static SparseSet set##TYPE;\
static TYPE* components##TYPE = NULL;\
static int count##TYPE = 0;\
\
EC_REGISTER_COMPONENT_H(TYPE);\
EC_ALLOC_COMPONENT_H(TYPE);\
EC_SET_COMPONENT_H(TYPE);\
EC_ADD_COMPONENT_H(TYPE);\
EC_GET_COMPONENT_H(TYPE);\
EC_FREE_COMPONENT_H(TYPE);

#define EC_COMPONENT_C(TYPE)\
EC_REGISTER_COMPONENT_C(TYPE)\
EC_ALLOC_COMPONENT_C(TYPE)\
EC_SET_COMPONENT_C(TYPE)\
EC_ADD_COMPONENT_C(TYPE)\
EC_GET_COMPONENT_C(TYPE)\
EC_FREE_COMPONENT_C(TYPE)

#endif // EC_ECS

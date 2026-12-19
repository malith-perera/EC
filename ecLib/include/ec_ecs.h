 /**
 * @file ec_ecs.h
 * @brief All aout ECS
 * @author Malith Perera 
 * @date 2026-12-9
 * @copyright (c) 2022 Malith Perera
 * @license MIT License
 */

#ifndef _EC_ECS_H_
#define _EC_ECS_H_

#include "ec_debug.h"
#include "ec_component.h"
#include "ec_macro.h"

#include "ec_entity.h"


#define EC_COMPONENT_ENTITY_QUEUE(TYPE) EC_CONCAT3(ec, TYPE, EntityQue)

// Initialize

#define EC_RESET_COMPONENT_H(TYPE)\
    void EC_FUNCTION_NAME(Reset, TYPE)\
    (\
    )

#define EC_RESET_COMPONENT_C(TYPE)\
    EC_RESET_COMPONENT_H(TYPE)\
    {\
        free(set##TYPE.sparse);\
        set##TYPE.sparse = NULL;\
        free(set##TYPE.dense);\
        set##TYPE.dense = NULL;\
        set##TYPE.count = 0;\
\
        free(component##TYPE);\
        component##TYPE = NULL;\
\
        count##TYPE = 0;\
        newCount##TYPE = 0;\
        Free_EcEntity_Queue(EC_COMPONENT_ENTITY_QUEUE(TYPE));\
        EC_COMPONENT_ENTITY_QUEUE(TYPE) = NULL;\
    }

#define EC_ADD_COMPONENT_H(TYPE)\
    void EC_FUNCTION_NAME(Add, TYPE)\
    (\
        EcEntity entity_id\
    )

#define EC_ADD_COMPONENT_C(TYPE)\
    EC_ADD_COMPONENT_H(TYPE)\
    {\
        EcEntityQueue *entityQue = EC_COMPONENT_ENTITY_QUEUE(TYPE);\
\
        if(entityQue == NULL)\
        {\
            entityQue = EcEntity_Queue();\
        }\
\
        EcEntity *newEnt = New_EcEntity();\
        *newEnt = entity_id;\
        Enqueue_EcEntity(entityQue, newEnt);\
\
Ec_Check_Queue(EcEntity, entityQue);\
        newCount##TYPE++;\
    }


// SET_COMPONENT

#define EC_SET_COMPONENT_H(TYPE)\
    void EC_FUNCTION_NAME(Set, TYPE)\
    (\
        EcEntity entity_id,\
        TYPE component_values\
    )

#define EC_SET_COMPONENT_C(TYPE)\
    EC_SET_COMPONENT_H(TYPE)\
    {\
        EcEntity index = sparse_get_index(&set##TYPE, entity_id);\
        memcpy(&component##TYPE[index], &component_values, sizeof(TYPE));\
    }


// GET_COMPONENT

#define EC_GET_COMPONENT_H(TYPE)\
    TYPE* EC_FUNCTION_NAME(Get, TYPE)\
    (\
        EcEntity entity_id\
    )

#define EC_GET_COMPONENT_C(TYPE)\
    EC_GET_COMPONENT_H(TYPE)\
    {\
        EcEntity index = set##TYPE.sparse[entity_id];\
        if (index >= set##TYPE.count){\
            return NULL;\
        }\
        return &component##TYPE[index];\
    }


#define EC_COMPONENT_H(TYPE)\
    EC_ALLOC_COMPONENT_H(TYPE);\
    EC_SET_COMPONENT_H(TYPE);\
    EC_ADD_COMPONENT_H(TYPE);\
    EC_GET_COMPONENT_H(TYPE);\
    EC_FREE_COMPONENT_H(TYPE);\
    EC_COUNT_COMPONENT_H(TYPE);\
    EC_RESET_COMPONENT_H(TYPE);


#define EC_COMPONENT_C(TYPE)\
    static SparseSet        set##TYPE = {0};\
    static TYPE             *component##TYPE = NULL;\
    static EcEntity         count##TYPE = 0;\
    static int32_t          newCount##TYPE = 0; /* new count may be a minus value */\
    static EcEntityQueue    *EC_COMPONENT_ENTITY_QUEUE(TYPE) = NULL;/* queue of entity ids for the component*/\
\
    EC_ALLOC_COMPONENT_C(TYPE)\
    EC_SET_COMPONENT_C(TYPE)\
    EC_ADD_COMPONENT_C(TYPE)\
    EC_GET_COMPONENT_C(TYPE)\
    EC_FREE_COMPONENT_C(TYPE)\
    EC_COUNT_COMPONENT_C(TYPE)\
    EC_RESET_COMPONENT_C(TYPE);

#endif // _EC_ECS_H_

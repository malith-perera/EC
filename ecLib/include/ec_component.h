#ifndef _EC_COMPONENT_H_
#define _EC_COMPONENT_H_

#include "ec_queue.h"
#include "ec_system.h"
#include "ec_macro.h"
#include "ec_spares.h"
#include "ec_debug.h"

uint16_t get_component_id();
void sparse_set_add(SparseSet* set, EcEntity entity_id);
void sparse_set_remove(SparseSet* set, EcEntity entity_id);
EcEntity sparse_get_index(SparseSet* set, EcEntity entity_id);


// ALLOC_COMPONENT

#define EC_ALLOC_COMPONENT_H(TYPE)\
    void EC_FUNCTION_NAME(Alloc, TYPE)()

#define EC_ALLOC_COMPONENT_C(TYPE)\
    EC_ALLOC_COMPONENT_H(TYPE)\
    {\
        if(newCount##TYPE != 0)\
        {\
            EcEntity ecComponentTotal = count##TYPE + newCount##TYPE;\
\
            EcEntity ecTotalEntity = Ec_Get_Total_Entity();\
            EcEntity ecLastTotalEntity = Ec_Get_Last_Total_Entity();\
\
            TYPE *newComponentArray = (TYPE *) realloc(component##TYPE, ecComponentTotal * sizeof(TYPE));\
            EcEntity *newSparseArray = (EcEntity *) realloc(set##TYPE.sparse, ecTotalEntity * sizeof(EcEntity));\
            EcEntity *newDenseArray = (EcEntity *) realloc(set##TYPE.dense, ecComponentTotal * sizeof(EcEntity));\
\
            if(newComponentArray != NULL)\
            {\
                if(newSparseArray != NULL)\
                {\
                    if(newDenseArray != NULL)\
                    {\
                        component##TYPE = newComponentArray;\
                        set##TYPE.sparse = newSparseArray;\
                        set##TYPE.dense = newDenseArray;\
\
                        if(newCount##TYPE > 0) \
                        {\
                            for(size_t i = ecLastTotalEntity; i < ecTotalEntity; i++)\
                            {\
                                set##TYPE.sparse[i] = INVALID_INDEX;\
                            }\
\
                            for(size_t i = count##TYPE; i < count##TYPE + newCount##TYPE; i++)\
                            {\
                                set##TYPE.dense[i] = INACTIVE_INDEX;\
                            }\
\
                            size_t i = count##TYPE;\
                            EcEntity *entity_id;\
                            for_queue(EC_COMPONENT_ENTITY_QUEUE(TYPE), entity_id)\
                            {\
                                set##TYPE.dense[i] = *entity_id;\
                                i++;\
                            }\
    \
                            count##TYPE += newCount##TYPE;\
                            newCount##TYPE = 0;\
                        }\
                        else\
                        {\
                            /* keep the biggest size */\
                        }\
\
                        return;\
                    }\
                    else\
                    {\
                        printf("Cannot allocate DenseArray\n");\
                        return;\
                    }\
                }\
                else\
                {\
                    printf("Cannot allocate ComponentArray\n");\
                    return;\
                }\
            }\
            else\
            {\
                printf("Cannot allocate ComponentArray\n");\
                return;\
            }\
        }\
        else\
        {\
            printf("%s components are not requested\n", #TYPE);\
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
    EcEntity EC_FUNCTION_NAME(Count, TYPE)()


#define EC_COUNT_COMPONENT_C(TYPE)\
    EC_COUNT_COMPONENT_H(TYPE)\
    {\
        return count##TYPE;\
    }


#endif //_EC_COMPONENT_H_

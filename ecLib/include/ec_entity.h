#ifndef _EC_ENTITY_H_
#define _EC_ENTITY_H_

#include "ec_array.h"
#include "ec_queue.h"
#include "ec_system.h"


typedef struct {
    EcEntity dense[MAX_ENTITIES];   // Active entity IDs පමණක් තබා ගනී
    EcEntity sparse[MAX_ENTITIES];  // Entity ID -> dense array index map කරයි
    EcEntity count;                 // Active entities ගණන
} EntitySet;


EC_VAR_H(EcEntity)
EC_ARRAY_H(EcEntity)
EC_QUEUE_H(EcEntity)


// Function Declarations
EcEntity Ec_Entity();
EcEntity Ec_Get_Total_Entity();
EcEntity Ec_Get_Last_Total_Entity();

EcEntityArray* Ec_Entity_Array(EcEntity size);

#endif // _EC_ENTITY_H_

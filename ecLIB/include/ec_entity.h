#ifndef _EC_ENTITY_H_
#define _EC_ENTITY_H_

#include "ec_array.h"

#include <stdint.h>
#include <stdbool.h>

typedef uint32_t EcEntity;

EC_ARRAY_H(EcEntity)

EcEntity
Ec_Entity();

EcEntityArray *
Ec_Entity_Array(uint32_t size);

#endif // _EC_ENTITY_H_

#ifndef _EC_SPARSE_H_
#define _EC_SPARSE_H_

#include "ec_system.h"

typedef struct SparseSet {
    EcEntity    *sparse;    // entity ids
    EcEntity    *dense;     // componet ids
    EcEntity    count;      // active component count
} SparseSet;

#endif // _EC_SPARSE_H_

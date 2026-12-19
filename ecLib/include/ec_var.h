#ifndef _EC_VAR_H_
#define _EC_VAR_H_

#include "ec_memory.h"
#include "ec_error.h"
#include "ec_debug.h"
#include "ec_macro.h"

#define EC_VAR_DEBUG 1

// Function name macros
#define EC_NEW_VAR_FUNCTION(TYPE)      EC_CONCAT(New_, TYPE)
#define EC_FREE_VAR_FUNCTION(TYPE)     EC_CONCAT(Free_, TYPE)
#define EC_CLONE_VAR_FUNCTION(TYPE)    EC_CONCAT(Clone, TYPE)
#define EC_COPY_VAR_FUNCTION(TYPE)     EC_CONCAT(Copy, TYPE)


/*---------*/
/* EC Free */
/*---------*/

#ifdef EC_MEMORY // if EC_MEMORY defined

#define EC_Free(var)\
    var->ec_mem->lock = EC_UNLOCK;\
    free(var)

#define EC_Free_Mem(var)\
    var->ec_mem->lock = EC_UNLOCK;\
    free(var)

#else // if not EC_MEMORY defined  

#define EC_Free(var) free(var)

#define EC_Free_Mem(var) free(var)

#endif // EC_MEMORY 


/*-----------------------*/
/* Function & Prototypes */
/*-----------------------*/

#define EC_VAR_FREE_H(TYPE)\
    void \
    EC_FREE_VAR_FUNCTION(TYPE)\
    (\
        void *var\
    )

#define EC_VAR_FREE_C(TYPE)\
    EC_VAR_FREE_H(TYPE)\
    {\
        free(var);\
        var = NULL;\
    }


/* Create memory for any variable type ex: var, arry, list, list var */
#define EC_VAR_CREATE(TYPE, var, line)\
    TYPE *var = (TYPE *) malloc(sizeof(TYPE));\
	EC_Memory_Add(var);\
    EC_ERROR_MEM_ALLOC(var, __FILE__, line)                 /* when memory allocation failed */\
    EC_DEBUG_PRINT_ADR("Create: ec var", var, line)         /* only when EC_DEBUG */


#define EC_VAR_NEW_H(TYPE)\
    TYPE *\
    EC_NEW_VAR_FUNCTION(TYPE)\
    (\
        void\
    )

#define EC_VAR_NEW_C(TYPE)\
    EC_VAR_NEW_H(TYPE)\
    {\
        EC_VAR_CREATE(TYPE, var, __LINE__)                      /* var is created variable */\
    \
        return var;\
    }

// Clone

#define EC_VAR_CLONE_H(TYPE)\
    TYPE *\
    EC_CLONE_VAR_FUNCTION(TYPE)\
    (\
        TYPE *var\
    )


// Clone variable var to var_clone
#define EC_VAR_CLONE_C(TYPE)\
    EC_VAR_CLONE_H(TYPE)\
    {\
        TYPE *var_clone = EC_NEW_VAR_FUNCTION(TYPE)();\
        memcpy(var_clone, var, sizeof(TYPE));\
        return var_clone;\
    }


#define EC_VAR_COPY_H(TYPE)\
    void \
    EC_COPY_VAR_FUNCTION(TYPE)\
    (\
        TYPE *var_copy,\
        TYPE *var\
    )


// Copy variable var to var_copy
#define EC_VAR_COPY_C(TYPE)\
    EC_VAR_COPY_H(TYPE)\
    {\
        *var_copy = *var;\
    }


/* All function prototypes */
#define EC_VAR_H(TYPE)\
    EC_VAR_FREE_H(TYPE);\
    EC_VAR_NEW_H(TYPE);\
    EC_VAR_CLONE_H(TYPE);\
    EC_VAR_COPY_H(TYPE);


/* All functions */
#define EC_VAR_C(TYPE)\
    EC_VAR_FREE_C(TYPE)\
    EC_VAR_NEW_C(TYPE)\
    EC_VAR_CLONE_C(TYPE)\
    EC_VAR_COPY_C(TYPE)


/* All prototypes and functions */
#define EC_VAR(TYPE)\
    EC_VAR_H(TYPE)\
    EC_VAR_C(TYPE)


#endif // _EC_VAR_H_

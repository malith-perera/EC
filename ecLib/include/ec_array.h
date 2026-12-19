#ifndef _EC_ARRAY_H_ 
#define _EC_ARRAY_H_

#include "ec_var.h"
#include "ec_macro.h"
#include "ec_memory.h"

#define ARRAY_size(x) (sizeof(x) / sizeof((x)[0]))

#define for_array(ec_array, aptr)\
    aptr = ec_array->var;\
    for (int EC_CONCAT(aptr, _i) = 0;\
         EC_CONCAT(aptr, _i) < ec_array->count;\
         aptr = ec_array->var + ++EC_CONCAT(aptr, _i))

#define Static_Array(type, array, size)\
    type EC_CONCAT(ec_c_, array)[size];\
    EC_CONCAT(type, Array) ec_array;\
    ec_array.var = EC_CONCAT(ec_c_, array);\
    ec_array.size = size;\
    ec_array.count = size;\
    EC_CONCAT(type, Array) * const array = &ec_array;
   

/* Function name macros */
#define EC_FREE_ARRAY_FUNCTION(TYPE)        EC_CONCAT3(Free_, TYPE, _Array) // memory Free
#define EC_UNLOCK_ARRAY_FUNCTION(TYPE)      EC_CONCAT3(Unlock_, TYPE, _Array)
#define EC_NEW_ARRAY_FUNCTION(TYPE)         EC_CONCAT2(TYPE, _Array)
#define EC_COPY_ARRAY_FUNCTION(TYPE)        EC_CONCAT3(Clone_, TYPE, _Array)
#define EC_REVERSE_ARRAY_FUNCTION(TYPE)     EC_CONCAT3(Reverse_, TYPE, _Array)
#define EC_SORT_ARRAY_FUNCTION(TYPE, SW)    EC_CONCAT3(TYPE, _Array_Sort_With_, SW)
#define EC_INT_ARRAY_FUNCTION(TYPE, SW)     EC_CONCAT3(TYPE, _Array_Int_, SW)
#define EC_STR_ARRAY_FUNCTION(TYPE, SW)     EC_CONCAT3(TYPE, _Array_Str_, SW)
#define EC_MAX_ARRAY_FUNCTION(TYPE, SW)     EC_CONCAT3(TYPE, _Array_Max_, SW)
#define EC_MIN_ARRAY_FUNCTION(TYPE, SW)     EC_CONCAT3(TYPE, _Array_Min_, SW)

/*
#define EC_FIND_ARRAY_FUNCTION_NAME(T, F) EC_CONCAT3(Find_, T, F)
#define EC_RESIZE_ARRAY_FUNCTION_NAME(TYPE) EC_CONCAT2(Resize_, T)
*/


// Structure macro 
#define EC_ARRAY_STRUCT(TYPE) TYPE##Array


// Function generating macros

#define EC_ARRAY_FREE_H(TYPE)\
    void \
    EC_FREE_ARRAY_FUNCTION(TYPE)\
    (\
        void *array\
    )

#define EC_ARRAY_FREE_C(TYPE)\
    EC_ARRAY_FREE_H(TYPE)\
    {\
        EC_ARRAY_STRUCT(TYPE) *a = (EC_ARRAY_STRUCT(TYPE) *) array;\
        EC_FREE(a->var);\
        EC_FREE(a);\
    }


#define EC_ARRAY_UNLOCK_H(TYPE)\

#define EC_ARRAY_UNLOCK_C(TYPE)\
    EC_ARRAY_UNLOCK_H(TYPE)\
    {\
        EC_ARRAY_STRUCT(TYPE) *v = (EC_ARRAY_STRUCT(TYPE) *) var;\
        v->ec_mem->lock = EC_UNLOCK;\
    }


#define EC_ARRAY_NEW_H(TYPE)\
    EC_ARRAY_STRUCT(TYPE) *\
    EC_NEW_ARRAY_FUNCTION(TYPE)\
    (\
        uint32_t size\
    )


#define EC_ARRAY_NEW_C(TYPE)\
    EC_ARRAY_NEW_H(TYPE)\
    {\
        EC_VAR_CREATE(EC_ARRAY_STRUCT(TYPE), ec_array, __LINE__)\
    \
        TYPE *array = (TYPE *) malloc (sizeof (TYPE) * size);\
    \
        if (array == NULL)\
        {\
            EC_Error_Mem_Alloc (__FILE__, __LINE__);\
            return NULL;\
        }\
    \
        ec_array->var = array;\
        ec_array->size = size;\
        ec_array->count = size;\
    \
        EC_Memory_Add(array);\
    \
        return ec_array;\
    }


/* Array_Clone
 * This function return exact clone of ec array.
 * But there is no inter connection between original and the clone
 */

#define EC_ARRAY_COPY_H(TYPE)\
    EC_ARRAY_STRUCT(TYPE) *\
    EC_COPY_ARRAY_FUNCTION(TYPE)\
    (\
        EC_ARRAY_STRUCT(TYPE) *array\
    )

#define EC_ARRAY_COPY_C(TYPE)\
    EC_ARRAY_COPY_H(TYPE)\
    {\
        EC_ARRAY_STRUCT(TYPE) *array_clone = EC_NEW_ARRAY_FUNCTION(TYPE) (array->size);\
    \
        memcpy (array_clone->var, array->var, sizeof(TYPE) * array->size);\
    \
        array_clone->size = array->size;\
    \
        return array_clone;\
    }


#define EC_ARRAY_REVERSE_H(TYPE)\
    void \
    EC_REVERSE_ARRAY_FUNCTION(TYPE)\
    (\
        EC_ARRAY_STRUCT(TYPE) *array\
    )


#define EC_ARRAY_REVERSE_C(TYPE)\
    EC_ARRAY_REVERSE_H(TYPE)\
    {\
        TYPE temp;\
    \
        for (uint32_t i = 0; i < (array->size) / 2; i++)\
        {\
            temp = array->var[i];\
            array->var[i] = array->var[array->size - (1 + i)];\
            array->var[array->size - 1 - i] = temp;\
        }\
    }


// EC_Array_Sort

#define EC_ARRAY_SORT_H(TYPE, SW)\
    void \
    EC_SORT_ARRAY_FUNCTION(TYPE, SW)\
    (\
        EC_ARRAY_STRUCT(TYPE)   *array\
    )

#define EC_ARRAY_SORT_C(TYPE, SW)\
    EC_ARRAY_SORT_H(TYPE, SW)\
    {\
        TYPE *min_ref;\
        TYPE temp;\
    \
        int j = 0;\
        int i = 0;\
    \
        for (i; i < array->size - 1; i++)\
        {\
            min_ref = &array->var[i];\
    \
            for (j = i + 1; j < array->size; j++)\
            {\
                if (array->var[j].SW < min_ref->SW)\
                {\
                    min_ref = &array->var[j];\
                }\
            }\
    \
            temp = array->var[i];\
            array->var[i] = *min_ref;\
            *min_ref = temp;\
        }\
    }


// Array Search

#define EC_ARRAY_INT_H(TYPE, SW)\
    int \
    EC_INT_ARRAY_FUNCTION(TYPE, SW)\
    (\
        EC_ARRAY_STRUCT(TYPE)   *array,\
        int                     search_value\
    )


#define EC_ARRAY_INT_C(TYPE, SW)\
    EC_ARRAY_INT_H(TYPE, SW)\
    {\
        TYPE *a;\
        for_array (array, a)\
        {\
            if (a->SW == search_value)\
            {\
                return EC_CONCAT(a, _i);\
            }\
        }\
    \
        return -1;\
    }


#define EC_ARRAY_STR_H(TYPE, SW)\
    int \
    EC_STR_ARRAY_FUNCTION(TYPE, SW)\
    (\
        EC_ARRAY_STRUCT(TYPE)   *array,\
        char                    *search_value\
    )

#define EC_ARRAY_STR_C(TYPE, SW)\
    EC_ARRAY_STR_H(TYPE, SW)\
    {\
        TYPE *a;\
        for_array (array, a)\
        {\
            if (strcmp(a->SW, search_value) == 0)\
            {\
                return EC_CONCAT(a, _i);\
            }\
        }\
    \
        return -1;\
    }


/* do it with internal refference sort array and keep it in global */
#define EC_ARRAY_SORTED_INT_FUNCTION(TYPE, SW)\
    int \
    EC_ARRAY_SORTED_INT_FUNCTION_NAME(TYPE, SW)\
    (\
        EC_ARRAY_STRUCT(TYPE)   *array,\
        int                     search_value\
    )\
    {\
        int lei, uei, mi;                                               /* lei = lower end index, uei = upper end index, mi = mid index */\
\
        lei = 0;\
        uei = array->size - 1;\
        mi = (lei + uei) / 2;\
\
        if (search_value < array->var[lei].SW)                        /* Search value is lower than minimum value */\
        {\
            return -1;\
        }\
        else if (search_value > array->var[uei].SW)                   /* Search value is grater than maximum value */\
        {\
            return -1;\
        }\
\
        while (1)\
        {\
            printf ("lei %d uei %d mi %d\n", lei, uei, mi);\
\
            if (search_value == array->var[mi].SW)\
            {\
                printf ("mi %d\n", mi);\
                return mi;\
            }\
            else if (search_value == array->var[lei].SW)\
            {\
                printf ("lei %d\n", lei);\
                return lei;\
            }\
            else if (search_value == array->var[uei].SW)\
            {\
                printf ("uei %d\n", uei);\
                return uei;\
            }\
            else if (search_value > array->var[mi].SW)\
            {\
                printf ("v > mi\n");\
                lei = mi + 1;\
                uei = uei - 1;\
                mi = (lei + uei) / 2;\
            }\
            else\
            {\
                printf ("v < mi\n");\
                uei = mi - 1;\
                lei = lei + 1;\
                mi = (lei + uei) / 2;\
            }\
\
            if (lei == uei)\
            {\
                if (search_value == array->var[lei].SW)\
                {\
                    printf ("lei = uei %d\n", lei);\
                    return lei;\
                }\
                else\
                {\
                    printf ("No search result found lei %d uei %d\n",\
                            lei, uei);\
                    return -1;\
                }\
            }\
        }\
    }


/* Search maximum var according to var attribute SW */

#define EC_ARRAY_MAX_H(TYPE, SW)\
    TYPE *\
    EC_MAX_ARRAY_FUNCTION(TYPE, SW)\
    (\
        EC_ARRAY_STRUCT(TYPE) *array\
    )

#define EC_ARRAY_MAX_C(TYPE, SW)\
    EC_ARRAY_MAX_H(TYPE, SW)\
    {\
        TYPE *max = &array->var[0];\
    \
        for (int i = 1; i < array->size; i++)\
        {\
            if (array->var[i].SW > max->SW)\
            {\
                max = &array->var[i];\
            }\
        }\
    \
        return max;\
    }


/* Search minimum var according to var attribute SW */

#define EC_ARRAY_MIN_H(TYPE, SW)\
    TYPE *\
    EC_MIN_ARRAY_FUNCTION(TYPE, SW)\
    (\
        EC_ARRAY_STRUCT(TYPE) *array\
    )


#define EC_ARRAY_MIN_C(TYPE, SW)\
    EC_ARRAY_MIN_H(TYPE, SW)\
    {\
        TYPE *min = &array->var[0];\
    \
        for (int i = 1; i < array->size; i++)\
        {\
            if (array->var[i].SW < min->SW)\
            {\
                min = &array->var[i];\
            }\
        }\
    \
        return min;\
    }

#define EC_ARRAY_H(TYPE)\
    typedef struct EC_ARRAY_STRUCT(TYPE) {\
        TYPE            *var;\
        uint32_t        size;\
        uint32_t        count;\
        EC_MEMORY_REF\
    } EC_ARRAY_STRUCT(TYPE);\
\
    EC_ARRAY_FREE_H(TYPE);\
    EC_ARRAY_UNLOCK_H(TYPE);\
    EC_ARRAY_NEW_H(TYPE);\
    EC_ARRAY_COPY_H(TYPE);\
    EC_ARRAY_REVERSE_H(TYPE);

#define EC_ARRAY_C(TYPE)\
    EC_ARRAY_FREE_C(TYPE)\
    EC_ARRAY_NEW_C(TYPE)\
    EC_ARRAY_COPY_C(TYPE)\
    EC_ARRAY_REVERSE_C(TYPE)

#define EC_ARRAY(TYPE)\
	EC_ARRAY_H(TYPE)\
	EC_ARRAY_C(TYPE)

// Sorting and serching

#define EC_ARRAY_SW_FUNCTION_PROTOTYPES(TYPE, SW)       /* SW for Search With or Sort With */\
    EC_ARRAY_SORT_H(TYPE, SW);\
    EC_ARRAY_INT_H(TYPE, SW);\
    EC_ARRAY_STR_H(TYPE, SW);\
    EC_ARRAY_MAX_H(TYPE, SW);\
    EC_ARRAY_MIN_H(TYPE, SW);

#define EC_ARRAY_SW_FUNCTIONS(TYPE, SW)             /* SW for Search With or Sort With */\
    EC_ARRAY_SORT_C(TYPE, SW)\
    EC_ARRAY_INT_C(TYPE, SW)\
    EC_ARRAY_MAX_C(TYPE, SW)\
    EC_ARRAY_MIN_C(TYPE, SW)


// Function prototypes for ec_array.c file

// reverse int array

void
Int_Array_Reverse
(
    int *array,
    int array_size
);


int *
Search_Int_Array
(
    int *array,
    int array_size,
    int search_value, // search search_value
    int search_times  // how much times search
);


int
Search_Sorted_Int_Array
(
    int *array,
    int array_size,
    int search_value
);

// find maximum number in an integer array
int
Find_Max_Int_Array
(
    int *array,
    int array_size
);


// find minimum number in an integer array
int
Find_Min_Int_Array
(
    int *array,
    int array_size
);

#endif // _EC_ARRAY_H_

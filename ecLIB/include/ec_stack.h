#ifndef _EC_STACK_H_
#define _EC_STACK_H_

#include "ec_var.h"
#include "ec_macro.h"

#include <stdio.h>

#define for_stack(stack, ec_var)\
    for(stack->stack_var = stack->first,\
        ec_var = stack->stack_var != NULL ? stack->stack_var->var: NULL;\
        stack->stack_var != NULL;\
        stack->stack_var = stack->stack_var != NULL ? stack->stack_var->next: NULL,\
        ec_var = stack->stack_var != NULL ? stack->stack_var->var: NULL)

/*----------------------*/
/* Function name macros */
/*----------------------*/

#define EC_STACK_FREE_FUNCTION(TYPE)       EC_CONCAT3(Free_, TYPE, _Stack)
#define EC_STACK_VAR_FREE_FUNCTION(TYPE)   EC_CONCAT3(Free_, TYPE, _StackVar)
#define EC_STACK_NEW_FUNCTION(TYPE)        EC_CONCAT3(New_, TYPE, _Stack)
#define EC_STACK_NEW_VAR_FUNCTION(TYPE)    EC_CONCAT2(TYPE, _StackVar)
#define EC_STACK_COPY_FUNCTION(TYPE)       EC_CONCAT3(Copy_, TYPE, _Stack)

#define EC_STACK_PUSH_FUNCTION(TYPE)       EC_CONCAT(Push_, TYPE)
#define EC_STACK_POP_FUNCTION(TYPE)        EC_CONCAT(Pop_, TYPE)
#define EC_STACK_SORT_FUNCTION(TYPE, SW)   EC_CONCAT4(Sort_, TYPE, _Stack_With_, SW)

/* Structure macros */
// defined in ec_memory.h

#define EC_STACK_STRUCT(TYPE)       EC_CONCAT(TYPE, Stack)
#define EC_STACK_VAR_STRUCT(TYPE)   EC_CONCAT(TYPE, StackVar)

#define EC_STACK_H(TYPE) EC_STACK_ADD_H(TYPE, EC_EMPTY, EC_EMPTY)

#define EC_STACK_ADD_H(TYPE, STACK_MEMBERS, STACK_VAR_MEMBERS)\
    typedef struct EC_STACK_VAR_STRUCT(TYPE) {\
        TYPE                                *var;\
        struct EC_STACK_VAR_STRUCT(TYPE)    *next;\
        STACK_VAR_MEMBERS\
    } EC_STACK_VAR_STRUCT(TYPE);\
\
    typedef struct EC_STACK_STRUCT(TYPE) {\
        EC_STACK_VAR_STRUCT(TYPE)   *first;\
        TYPE                        *var;\
        EC_STACK_VAR_STRUCT(TYPE)   *stack_var;\
        STACK_MEMBERS\
        EC_MEMORY_REF\
    } EC_STACK_STRUCT(TYPE);\
\
    EC_STACK_VAR_FREE_H(TYPE);\
    EC_STACK_FREE_H(TYPE);\
    EC_STACK_NEW_H(TYPE);\
    EC_STACK_NEW_VAR_H(TYPE);\
    EC_STACK_PUSH_H(TYPE);\
    EC_STACK_POP_H(TYPE);\
    EC_STACK_COPY_H(TYPE);

/*-----------------------------*/
/* Function & Prototype macros */
/*-----------------------------*/

#define EC_STACK_VAR_FREE_H(TYPE)\
    void \
    EC_STACK_VAR_FREE_FUNCTION(TYPE)\
    (\
        EC_STACK_STRUCT(TYPE) *stack\
    )

#define EC_STACK_VAR_FREE_C(TYPE)\
    EC_STACK_VAR_FREE_H(TYPE)\
    {\
        EC_STACK_VAR_STRUCT(TYPE) *temp;\
        if (stack->first != NULL)\
        {\
            temp = stack->first;\
            stack->first = stack->first->next;\
            free (temp);\
        }\
    }


/******* stack free functions not finished yet */

#define EC_STACK_FREE_H(TYPE)\
    void \
    EC_STACK_FREE_FUNCTION(TYPE)\
    (\
        void *stack\
    )

#define EC_STACK_FREE_C(TYPE)\
    EC_STACK_FREE_H(TYPE)\
    {\
        EC_STACK_STRUCT(TYPE) *s = (EC_STACK_STRUCT(TYPE)*) stack;\
    }

#define EC_STACK_NEW_H(TYPE)\
    EC_STACK_STRUCT(TYPE) *\
    EC_STACK_NEW_FUNCTION(TYPE)\
    (\
        void\
    )

#define EC_STACK_NEW_C(TYPE)\
    EC_STACK_NEW_H(TYPE)\
    {\
        EC_VAR_CREATE(EC_STACK_STRUCT(TYPE), new_stack, __LINE__)  /*TYPE *var is in this macro in ec_var.h*/\
        new_stack->first = NULL;\
        new_stack->var = NULL;\
        new_stack->stack_var = NULL;\
\
        return new_stack;\
    }


#define EC_STACK_NEW_VAR_H(TYPE)\
    EC_STACK_VAR_STRUCT(TYPE) *\
    EC_STACK_NEW_VAR_FUNCTION(TYPE)\
    (\
        void\
    )

/* New Stack Variable Method */

#define EC_STACK_NEW_VAR_C(TYPE)\
    EC_STACK_NEW_VAR_H(TYPE)\
    {\
    }


#define EC_STACK_PUSH_H(TYPE)\
    void \
    EC_STACK_PUSH_FUNCTION(TYPE)\
    (\
        EC_STACK_STRUCT(TYPE)   *stack,\
        TYPE                    *var\
    )

#define EC_STACK_PUSH_C(TYPE)\
    EC_STACK_PUSH_H(TYPE)\
    {\
        EC_VAR_CREATE(EC_STACK_VAR_STRUCT(TYPE), stack_var, __LINE__);\
        stack_var->var = var;\
        stack_var->next = stack->first;\
        stack->first = stack_var;\
    }


#define EC_STACK_POP_H(TYPE)\
    EC_STACK_VAR_STRUCT(TYPE) *\
    EC_STACK_POP_FUNCTION(TYPE)\
    (\
        EC_STACK_STRUCT(TYPE) *stack\
    )

#define EC_STACK_POP_C(TYPE)\
    EC_STACK_POP_H(TYPE)\
    {\
        if (stack->first == NULL)\
        {\
            return NULL;\
        }\
\
        EC_STACK_VAR_STRUCT(TYPE) *pop_var = stack->first;\
        stack->first = stack->first->next;\
\
        return pop_var;\
    }


// Copy stack
//
#define EC_STACK_COPY_H(TYPE)\
    EC_STACK_STRUCT(TYPE) *\
    EC_STACK_COPY_FUNCTION(TYPE)\
    (\
        EC_STACK_STRUCT(TYPE) *stack\
    )

#define EC_STACK_COPY_C(TYPE)\
    EC_STACK_COPY_H(TYPE)\
    {\
        EC_STACK_STRUCT(TYPE) *stack_copy = EC_STACK_NEW_FUNCTION(TYPE)();\
        EC_STACK_STRUCT(TYPE) *stack_temp = EC_STACK_NEW_FUNCTION(TYPE)();\
\
        EC_STACK_VAR_STRUCT(TYPE) *var;\
\
        TYPE *ec_var;\
        for_stack(stack, ec_var)\
        {\
            EC_STACK_PUSH_FUNCTION(TYPE)(stack_temp, ec_var);\
        }\
\
        for_stack(stack_temp, ec_var)\
        {\
            EC_STACK_PUSH_FUNCTION(TYPE)(stack_copy, ec_var);\
        }\
\
        return stack_copy;\
    }


#define EC_STACK_C(TYPE)\
    EC_STACK_VAR_FREE_C(TYPE)\
    EC_STACK_FREE_C(TYPE)\
    EC_STACK_NEW_C(TYPE)\
    EC_STACK_NEW_VAR_C(TYPE)\
    EC_STACK_PUSH_C(TYPE)\
    EC_STACK_POP_C(TYPE)\
    EC_STACK_COPY_C(TYPE)


#define EC_STACK(TYPE)\
	EC_STACK_H(TYPE)\
	EC_STACK_C(TYPE)

#endif // _EC_STACK_H_


/*-------------------------------------------------------------------------------------*
 *                                  Stack Drop Method                                  *
 *=====================================================================================*/

//void
//EC_STACK_DROP_FUNCTION(TYPE)
//(
    //EC_STACK_STRUCT(TYPE) *list,
    //EC_STACK_VAR_STRUCT(TYPE) *item
//)
//{
    //if (item == list->first)  // drop the first item in the list
    //{
        //if (item->next == NULL)
        //{
            //list->first = NULL;
        //}
        //else
        //{
            //item->next->previous  = NULL;
            //list->first = item->next;
        //}
    //}
    //else if (item == list->last) // drop the last item in the list
    //{
        //item->previous->next = NULL;
    //}
    //else
    //{
        //item->previous->next = item->next;
        //item->next->previous = item->previous;
    //}
//}


/*-------------------------------------------------------------------------------------*
 *                                  Stack Free Variable Method                         *
 *=====================================================================================*/

//void
//EC_STACK_FREE_VAR_FUNCTION(TYPE)
//(
    //EC_STACK_STRUCT(TYPE) *list,
    //EC_STACK_VAR_STRUCT(TYPE) *item
//)
//{
    //EC_STACK_DROP_FUNCTION(TYPE) (list, item);
    //free (item);
//}


/*-------------------------------------------------------------------------------------*
 *                                  Stack Free Stack Method                            *
 *=====================================================================================*/

/*void*/
//EC_STACK_FREE_STACK_FUNCTION(TYPE)
//(
  //void *list_ptr
//)
//{
  //EC_STACK_STRUCT(TYPE) **list;

  //*list = (EC_STACK_STRUCT(TYPE) *) list_ptr;

  //EC_STACK *current, *temp;

  //current = *(*list)->first;

  //while (current != NULL)
  //{
    //temp = current;
    //current = current->next;
    //free (temp);
    //temp = NULL;
  //}
//}

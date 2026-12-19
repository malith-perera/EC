#ifndef _EC_DEBUG_H_
#define _EC_DEBUG_H_

#include <stdio.h>
#include <stddef.h>
#include <stdarg.h> 

#ifndef EC_MSG_WIDTH
#define EC_MSG_WIDTH 80
#endif


void
EC_Debug_Print_Adr (char *msg, void *adr);

#ifndef EC_DEBUG
#define EC_DEBUG
#endif


#ifdef EC_DEBUG

#define EC_DEBUG_PRINT_ADR(msg, adr, line)\
    printf ("%-7s> %-*s %p\n", "", EC_MSG_WIDTH, msg, adr);


#define  Ec_Check(arg)\
    printf("\n%s:\n", __FILE__); \
    printf("line %d: %s\n", __LINE__, #arg);


#define Ec_Check_Queue(TYPE, que)\
    printf("\n%s:\n", __FILE__); \
    printf("line %d: Check Queue Type %s\n", __LINE__, #TYPE);\
    TYPE *q;\
    size_t i = 0;\
    for_queue(que, q)\
    {\
        printf("%p -> ", q);\
        i++;\
    }\
    printf("%s is a queue with %lu element(s)\n", #TYPE, i);\

#else

#define EC_DEBUG_PRINT_ADR(msg, adr, line)

#define EC_Check(...)

#endif


size_t
EC_Debug_Required_String_Size(char s[]);


#define EC_DEBUG_REQUIRED_STRING_SIZE(var)\
    printf("%s: %d\nRequired size: %ld\nAlloced size : %ld\n", __FILE__, __LINE__, EC_Check_Required_String_Size(var), sizeof(var));




#if 0  // use to check required string size 
EC_CHECK_REQUIRED_STRING_SIZE(main_file)
#endif


#endif // EC_DEBUG_H

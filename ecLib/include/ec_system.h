#ifndef _EC_SYSTEM_H_
#define _EC_SYSTEM_H_

#include <stdint.h>

#define MAX_ENTITIES 1000

// EcEntity size

#if MAX_ENTITIES < UINT8_MAX 
typedef uint8_t EcEntity;
#define INVALID_INDEX UINT8_MAX
#define INACTIVE_INDEX UINT8_MAX

#elif MAX_ENTITIES < UINT16_MAX 
typedef uint16_t EcEntity;
#define INVALID_INDEX UINT16_MAX
#define INACTIVE_INDEX UINT16_MAX

#elif MAX_ENTITIES < UINT32_MAX 
typedef uint32_t EcEntity;
#define INVALID_INDEX UINT32_MAX
#define INACTIVE_INDEX UINT32_MAX

#elif MAX_ENTITIES < UINT64_MAX 
typedef uint64_t EcEntity;
#define INVALID_INDEX UINT64_MAX
#define INACTIVE_INDEX UINT64_MAX

#else
typedef uint64_t EcEntity;
#define INVALID_INDEX UINT64_MAX
#define INACTIVE_INDEX UINT64_MAX

#endif

#endif  // _EC_SYSTEM_H_

#ifndef COMPONENT_H
#define COMPONENT_H

#include "ec_ecs.h"

/*----------------*/
/* New Components */
/*----------------*/

// Position
struct Position {
	float x;
	float y;
};

typedef struct Position Position;
EC_COMPONENT_H(Position)

typedef struct Position StartPosition;
EC_COMPONENT_H(StartPosition)

struct Velocity {
	float x;
	float y;
};

typedef struct Velocity Velocity;
EC_COMPONENT_H(Velocity)

EcEntityQueue*
Test_Get_Entity_Queue();

#endif // COMPONENT_H

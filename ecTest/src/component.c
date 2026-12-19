#include "component.h"

EC_COMPONENT_C(Position)
EC_COMPONENT_C(StartPosition)
EC_COMPONENT_C(Velocity)

EcEntityQueue*
Test_Get_Entity_Queue()
{
    return EC_COMPONENT_ENTITY_QUEUE(Position);
}

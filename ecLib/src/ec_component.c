#include "ec_component.h"

/*-----------*/
/* Component */
/*-----------*/

// Component id
static uint16_t ecComponentId = 1;


uint16_t
get_component_id()
{
   return ecComponentId++; 
}


void
sparse_set_add(SparseSet* set, EcEntity entity_id)
{
    set->sparse[entity_id] = set->count;
    set->dense[set->count] = entity_id;
    set->count += 1;
}


EcEntity
sparse_get_index(SparseSet* set, EcEntity entity_id)
{
    if(set->sparse[entity_id] != INVALID_INDEX)
    {
        return set->sparse[entity_id]; 
    }

    return INVALID_INDEX;
}


void
sparse_set_remove(SparseSet* set, EcEntity entity_id)
{
    // Last sparse set index copy to removed entity location
    EcEntity index = set->sparse[entity_id];

    if (index >= set->count)
    {
        // Error handling: entity not found
        printf("entity not found to remove\n");
        return;
    }

    EcEntity last_entity_id = set->dense[set->count - 1];
    set->dense[index] = last_entity_id;
    set->sparse[last_entity_id] = index;
    set->count--;
}

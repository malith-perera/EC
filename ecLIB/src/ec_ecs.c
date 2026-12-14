/**
 * @file ec_ecs.c
 * @brief All about ECS 
 * @author Malith Perera
 * @date 2026-12-13
 *
 * @copyright (c) 2026 Malith Perera
 * @license MIT License
 */

#include "ec_ecs.h"

EC_QUEUE_C(EcEntCom)


/*-----------*/
/* Component */
/*-----------*/

void
init_component(SparseSet* set)
{
    int capacity = 1024;

    if (set->count >= set->capacity)
    {
        set->capacity = set->capacity + capacity;

        void *newPtr = realloc(set, set->capacity * sizeof(int));

        if (newPtr != NULL)
        {
            set = newPtr;
        } else {
        }
    }
}

void
sparse_set_add(SparseSet* set, int entity_id)
{
    if (set->count >= set->capacity)
    {
        // Error handling: capacity exceeded
        printf("entity spareset count greater than capacity\n");
        return;
    }

    set->sparse[entity_id] = set->count;
    set->dense[set->count] = entity_id;
    set->count += 1;
}

int
sparse_get_index(SparseSet* set, int entity_id)
{
  return set->sparse[entity_id];
}

void
sparse_set_remove(SparseSet* set, int entity_id)
{
    // Last sparse set index copy to removed entity location
    int index = set->sparse[entity_id];

    if (index >= set->count)
    {
        // Error handling: entity not found
        printf("entity not found to remove\n");
        return;
    }

    int last_entity_id = set->dense[set->count - 1];
    set->dense[index] = last_entity_id;
    set->sparse[last_entity_id] = index;
    set->count--;
}

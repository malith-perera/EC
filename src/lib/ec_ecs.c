#include "ec_ecs.h"
#include <stdio.h>

// Entity

static EcEntity* entities = NULL;
static int entity_count = 0;
static int entity_capacity = 0;

EcEntity EC_Entity()
{
    if (entity_count >= entity_capacity)
    {
        entity_capacity += 1024;
        entities = realloc(entities, entity_capacity * sizeof(EcEntity));
    }

    EcEntity entity = entity_count++;
    entities[entity] = entity;

    return entity;
}


// Component

void init_component(SparseSet* set, int capacity)
{
    if (set->count >= set->capacity)
    {
        set->capacity = set->capacity + capacity;
        set->sparse = realloc(set, set->capacity * sizeof(int));
        set->dense = realloc(set, set->capacity * sizeof(int));
    }
}

void sparse_set_add(SparseSet* set, int entity_id)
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

int sparse_get_index(SparseSet* set, int entity_id)
{
  return set->sparse[entity_id];
}

void sparse_set_remove(SparseSet* set, int entity_id)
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

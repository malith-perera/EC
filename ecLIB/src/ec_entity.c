#include "ec_entity.h"
#include <stdio.h>
#include <string.h>

EC_ARRAY_C(EcEntity)

// use a deactive entity queue
static EcEntity *activeEntity = NULL;
static uint32_t entity_count = 0;
static uint32_t entity_capacity = 0;


/**
 * @brief ගණිතමය එකතුව ගණනය කිරීම
 * 
 * Function එකේ දීර්ඝ විස්තරය
 * 
 * @param a පළමු අංකය
 * @param b දෙවන අංකය
 * @return එකතුව
 */

EcEntity
Ec_Entity()
{
    if (entity_count >= entity_capacity)
    {
        entity_capacity += 1024;

        EcEntity *actent = realloc(activeEntity, entity_capacity * sizeof(bool));

        if(actent != NULL)
        {
            activeEntity = actent;
            actent = NULL;
        }
        else
        {
            printf("Cannot create activeEntity count");
        }
    }

    return entity_count++;
}


EcEntityArray *
Ec_Entity_Array(uint32_t size)
{
    EcEntityArray *entityArray = EcEntity_Array(1);
    entityArray->var = (EcEntity *) malloc(sizeof(EcEntity) * size); 
    entityArray->length = size;

    for(uint32_t i = 0; i < size; i++)
    {
        EcEntity entity_id = Ec_Entity();
        activeEntity[entity_id] = true;
        entityArray->var[i] = entity_id; 
    }

    return entityArray;
}

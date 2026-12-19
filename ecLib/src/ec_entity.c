#include "ec_entity.h"
#include <stdbool.h>
#include <stdint.h>

EC_VAR_C(EcEntity)
EC_ARRAY_C(EcEntity)
EC_QUEUE_C(EcEntity)

// use a deactive entity queue
static EcEntity ecTotalEntity = 0;
static EcEntity ecLastTotalEntity = 0;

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
Ec_Get_Total_Entity()
{
    return ecTotalEntity;
}


EcEntity
Ec_Get_Last_Total_Entity()
{
    return ecLastTotalEntity;
}


EcEntity
Ec_Entity()
{
    return ecTotalEntity++;
}


EcEntityArray *
Ec_Entity_Array(EcEntity size)
{
    EcEntityArray *entityArray  = EcEntity_Array(size); 

    EcEntity *entity;
    for_array(entityArray, entity) {
        EcEntity entity_id = Ec_Entity();
        *entity = entity_id; 
    } 

    return entityArray;
}


// 1. ආරම්භ කිරීම (Initialize)
void init_set(EntitySet *set) {
    set->count = 0;
    for (size_t i = 0; i < MAX_ENTITIES; i++) {
        set->sparse[i] = INVALID_INDEX;
    }
}

// 2. Entity එකක් Active දැයි පරීක්ෂා කිරීම - O(1) Speed!
bool is_active(EntitySet *set, EcEntity entity_id) {
    EcEntity dense_idx = set->sparse[entity_id];
    // dense_idx වලංගු නම් සහ dense array එකේ එම තැන ඇත්තේ මෙම entity_id නම් එය active වේ
    return (dense_idx < set->count) && (set->dense[dense_idx] == entity_id);
}

// 3. Entity එකක් Active කිරීම (Add) - O(1) Speed!
void activate_entity(EntitySet *set, EcEntity entity_id) {
    if (is_active(set, entity_id)) return; // දැනටමත් active නම් ඉවත් වන්න

    EcEntity new_index = set->count;
    set->dense[new_index] = entity_id;   // Dense array එකේ අගට එකතු කරයි
    set->sparse[entity_id] = new_index;  // Sparse array එකේ එම index එක සටහන් කරයි
    set->count++;
}

// 4. Entity එකක් Deactivate කිරීම (Swap & Pop) - O(1) Speed!
void deactivate_entity(EntitySet *set, EcEntity entity_id) {
    if (!is_active(set, entity_id)) return;

    EcEntity index_to_remove = set->sparse[entity_id];
    EcEntity last_entity = set->dense[set->count - 1]; // අවසාන active entity එක

    // ඉවත් කරන තැනට අවසාන entity එක ගෙන ඒම (හිස් තැන් ඇති නොවීමට)
    set->dense[index_to_remove] = last_entity;
    set->sparse[last_entity] = index_to_remove;

    set->sparse[entity_id] = INVALID_INDEX;
    set->count--;
}

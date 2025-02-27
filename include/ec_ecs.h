#include "ec.h" 

#ifndef EC_ECS_H
#define EC_ECS_H


/*--------*/
/* Entity */
/*--------*/

struct Entity {
    int n; /*number of active entities*/
    int m; /*number of maximum entities*/
};

typedef struct Entity Entity;

typedef Entity EntityType;

EC_VAR_H(Entity);
EC_LIST_H(Entity)


Entity *
New_Entity(Entity *entity);


EntityList *
New_Entity_List(EntityList *entity_list, int n, int M);


/*-----------*/
/* Component */
/*-----------*/

#define EC_COMPONENT_LIST_MEMBERS\
    int n; /* active number of entities in a component type */\
    int m; /* maximum number of entities in a component type */

#define EC_COMPONENT_LIST_VAR_MEMBERS\
    int m; /* maximum number of entities in component array */

#define New_Component_H(component, array)\
    extern int ecN##array;\
    extern int ecM##array;\
    extern component *array;\
    EC_VAR_H(component)\
    EC_EXT_LIST_H(component, EC_COMPONENT_LIST_MEMBERS, EC_COMPONENT_LIST_VAR_MEMBERS)\
    extern component##List *list##component


#define New_Component(component, array)\
    int ecN##array;\
    int ecM##array;\
    component *array;\
    EC_VAR_C(component)\
    EC_LIST_C(component);\
    component##List *list##component


/*------------------*/
/* Entity Component */
/*------------------*/

#define EC_LIST_ENTITY_COMPONENT_MEMBERS EC_EMPTY

#define EC_LIST_ENTITY_COMPONENT_VAR_MEMBERS\
    int m; /* for maximum number of entities */


struct EntityComponent {
    int I;
    void *array;
};

typedef struct EntityComponent EntityComponent;

EC_VAR_H(EntityComponent)
EC_EXT_LIST_H(EntityComponent, EC_LIST_ENTITY_COMPONENT_MEMBERS, EC_LIST_ENTITY_COMPONENT_VAR_MEMBERS)


#define EC_Get(component, entity_component, entity_id)\
    &(*(component **) entity_component##component.array)[entity_component##component.I + entity_id]


#define Entity_Component_H(entity, component)\
    extern EntityComponent *entity##component##List;\
    extern EntityComponent entity##component

#define Entity_Component(entity, component)\
    EntityComponent *entity##component##List;\
    EntityComponent entity##component


#define Free_Component(array)\
    ({\
        if(array != NULL) {\
            free(array);\
            array = NULL;\
        }\
    })


#define Assign(entity, arr, entity_component)\
    entity_component.I = ecN##arr;\
    entity_component.array = &arr;\
    ecN##arr += entity->n;\
    ecM##arr += entity->m


#define Allocate(component, array)\
    array = (component*) malloc(sizeof(component) * ecM##array);


#endif // EC_ECS_H

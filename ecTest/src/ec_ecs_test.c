#include "ec_ecs_test.h"
#include "ec_entity_test.h"
#include "component.h"

#include <assert.h>

#include "ec_debug.h"

void
Test_Add_Component()
{
    EcEntity player = Ec_Entity();
    Add_Position(player);
    Add_Velocity(player);

    EcEntityQueue *eq;
    eq = Test_Get_Entity_Queue();

    assert(eq != NULL);
/*
    EcEntity *ent;
    for_queue(eq, ent) {
        printf("%ul\n", *ent);
        assert(*ent == 1);
    }
*/
}

void
Test_Alloc_Components()
{
    // New entity player
    EcEntity enemy = Ec_Entity();
    Add_Position(enemy);
    Add_Velocity(enemy);
    //
    // After the all entity component additions use Alloc_Component()
    // This line allocate memory for all newly added components
//    Alloc_Component(Position);
//    Alloc_Component(Velocity);
//
//    const Position player_init_pos = {100.0f, 200.0f};
//    const Velocity player_init_vel = {50.0f, 60.0f};
//
//    Set_Position(enemy, player_init_pos);
//    Set_Velocity(enemy, player_init_vel);
//
//    Position *pl_pos = Get_Position(enemy);
//    Velocity *pl_vel = Get_Velocity(enemy);
//
//    // Testing
//    assert(pl_pos->x == 100.0 && pl_pos->y == 200.0);
//    printf("Player position: (%f, %f)\n", pl_pos->x, pl_pos->y);
//
//
//    assert(pl_vel->x == 50.0 && pl_vel->y == 60.0 );
//    printf("Player velocity: (%f, %f)\n", pl_vel->x, pl_vel->y);


    // Free
    Free_Velocity();
    Free_Position();
}


void
Run_Test_Ecs()
{
    Test_All_EC_Entity();

    Test_Add_Component();

    Test_Alloc_Components();
}

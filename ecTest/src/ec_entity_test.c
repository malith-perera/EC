#include "ec_entity_test.h"
#include "ec_entity.h"

void
Test_EC_Entity()
{
    EcEntity player = Ec_Entity();
    assert(player == 0);
    
    EcEntity enemy = Ec_Entity();
    assert(enemy == 1);

    EcEntity ghost = Ec_Entity();
    assert(ghost == 2);

    printf("Test: EC_Entity() ok\n");
}


void
Test_EC_Entity_Array()
{
    EcEntityArray *enemyArray = Ec_Entity_Array(4);

    assert(enemyArray->var[0] == 3);
    assert(enemyArray->var[1] == 4);
    assert(enemyArray->var[2] == 5);
    assert(enemyArray->var[3] == 6);

    EcEntityArray *robotArray = Ec_Entity_Array(4);

    assert(robotArray->var[0] == 7);
    assert(robotArray->var[1] == 8);
    assert(robotArray->var[2] == 9);
    assert(robotArray->var[3] == 10);

    printf("Test: EC_Entity_Array() ok\n");

    EcEntity enemyArr[4] = {3, 4, 5, 6};

    int i = 0;

    EcEntity *enemy; 
    for_array(enemyArray, enemy) {
        assert(*enemy == enemyArr[i++]);
    }

    printf("Test: EC_Entity_Array() for_array loop test 1 ok\n");

    EcEntity robotArr[4] = {7, 8, 9, 10};

    i = 0;

    EcEntity *robot; 
    for_array(robotArray, robot) {
        assert(*robot == robotArr[i++]);
    }

    printf("Test: EC_Entity_Array() for_array loop test 2 ok\n");
}


void
Test_All_EC_Entity()
{
    Test_EC_Entity();
    Test_EC_Entity_Array();
}

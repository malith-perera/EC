/*--------*/
/* Syntax */
/*--------*/

/** Because EC is an entity component system there are three things to consider.
These are Entity, Component and System
*/

typedef int Entity;

typedef struct Position {
    float x;
    float y;
} Position;

typedef Position StartPosition;
typedef Position EndPosition;

typedef struct PositionList {
    Position *position;
    PositionList *next;
} PositionList;

typedef PositionList StartPositionList;

// Entity variable (An integer variable)
Entity player;

// Component variable (A Position type variable)
Position position;
Position playerPosition;
StartPosition playerStartPosition;

// Entity array (An integer array of entity_ids)
Entity enemy[5];

// Component array (A Position type array)
Position positionArray[5];
Position enemyPositionArray[5];
StartPosition enemyStartPositionArray[5];

// Entity list (An integer list of entity_ids)
Entity *playerList;

// Component list (A list of entity_ids)
PositionList positionList;
PositionList enemyPositionList;
StartPositionList

// Entity queue (integer queue of entity_ids)
EnemyQueue enemyQueue;

// Component queue (A queue of Positions)
PositionQueue positionQueue;
PositionQueue enemyPositionQueue;
StartPositionList

// Entity stack (integer stack  of entity_ids)
EnemyStack enemyStack;

// Component stack (A queue of Positions)
PositionStack positionStack;
PositionStack enemyPositionStack;
StartPositionList

// Entity Function
New_Player()
Free_Player()

// Component Function
Set_Position()

Free_Position()
Free_Position_Array()
Free_Position_List()

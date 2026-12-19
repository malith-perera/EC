/*Todo */
/* ***************** should do a empty queue dequeue test */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#include "ec_queue_test.h"

void
Test_New_Queue ()
{
    EC_Test_Print_Title (__func__, __FILE__);

    EC_Test_Print_Subtitle ("Create student stack");

    StudentQueue* stq = Student_Queue ();
    EC_Error_Print_Msg ("Create new queue", "OK");

    assert (stq != NULL);
    EC_Test_Print_Msg ("Initaial stack == NULL", "OK", __LINE__);

    assert (stq->first == NULL);
    EC_Test_Print_Msg ("stq->first == NULL", "OK", __LINE__);

    assert (stq->last == NULL);
    EC_Test_Print_Msg ("stq->last == NULL", "OK", __LINE__);

    assert (stq->var == NULL);
    EC_Test_Print_Msg ("stq->var == NULL", "OK", __LINE__);
}


void
Test_Enqueue_Queue ()
{
    EC_Test_Print_Title (__func__, __FILE__);

    EC_Test_Print_Subtitle ("Create student queue");

    StudentQueue* stq = Student_Queue ();

    // Enqueue st0
    Student_Enqueue(stq, st0);
    assert (Student_Compare(stq->first->var, st0)); 
    assert (Student_Compare(stq->last->var, st0)); 
    assert (stq->last->next == NULL); 
    EC_Test_Print_Msg ("st0 enqueued", "OK", __LINE__);

    // Enqueue st1
    Student_Enqueue(stq, st1);
    assert (Student_Compare(stq->first->var, st0)); 
    assert (Student_Compare(stq->last->var, st1)); 
    assert (stq->last->next == NULL); 
    EC_Test_Print_Msg ("st1 enqueued", "OK", __LINE__);

    // Enqueue st2
    Student_Enqueue(stq, st2);
    assert (Student_Compare(stq->first->var, st0)); 
    assert (Student_Compare(stq->first->next->var, st1)); 
    assert (Student_Compare(stq->last->var, st2)); 
    assert (stq->last->next == NULL); 
    EC_Test_Print_Msg ("st2 enqueued", "OK", __LINE__);
}


void
Test_Dequeue_Queue ()
{
    EC_Test_Print_Title (__func__, __FILE__);

    EC_Test_Print_Subtitle ("student dequeue");

    StudentQueue *stq = Student_Queue();

    Student_Enqueue(stq, st0);
    Student_Enqueue(stq, st1);
    Student_Enqueue(stq, st2);

    StudentQueueVar *stqv;

    stqv = Student_Dequeue(stq);
    assert (Student_Compare(stqv->var, st0)); 
    EC_Test_Print_Msg ("st0 dequeued", "OK", __LINE__);

    stqv = Student_Dequeue(stq);
    assert (Student_Compare(stqv->var, st1)); 
    EC_Test_Print_Msg ("st1 dequeued", "OK", __LINE__);

    stqv = Student_Dequeue(stq);
    assert (Student_Compare(stqv->var, st2)); 
    EC_Test_Print_Msg ("st2 dequeued", "OK", __LINE__);
}


void
Test_Queue_For_Queue ()
{
    EC_Test_Print_Title (__func__, __FILE__);

    EC_Test_Print_Subtitle ("student for_queue");

    int i = 0;

    StudentQueue *stq = Student_Queue ();

    Student_Enqueue(stq, st0);
    Student_Enqueue(stq, st1);
    Student_Enqueue(stq, st2);
    Student_Enqueue(stq, st3);
    Student_Enqueue(stq, st4);

    i = 0;
    Student *st;
    for_queue (stq, st)
    {
        assert (Student_Compare(st, &students[i])); 
        i++;
    }
    EC_Test_Print_Msg ("for_queue", "OK", __LINE__);
}


void
Test_Queue_Copy ()
{
    EC_Test_Print_Title (__func__, __FILE__);

    EC_Test_Print_Subtitle ("student copy");

    int i = 0;

    StudentQueue *stq = Student_Queue ();

    Student_Enqueue(stq, st0);
    Student_Enqueue(stq, st1);
    Student_Enqueue(stq, st2);
    Student_Enqueue(stq, st3);
    Student_Enqueue(stq, st4);
    EC_Test_Print_Msg ("enqueued", "OK", __LINE__);

    StudentQueue *stq2 = Student_Queue_Copy(stq);
    EC_Test_Print_Msg ("copy stq to stq2", "OK", __LINE__);

    i = 0;
    Student *st;
    for_queue (stq2, st)
    {
        assert (Student_Compare(st, &students[i])); 
        i++;
    }
    assert (i == 5);
    EC_Test_Print_Msg ("stq copied to stq2", "OK", __LINE__);
}

void
Fixed_Queue_Test()
{
    int start = 0;
    int size = 5;
    int count = 0;

    int array[size];
    memset(array, 0, size * sizeof(int)); 

    int val = 0;

    assert(start == 0 && count == 0 && array[0] == 0); 

    // Test fixed_enqueue
    fixed_enqueue(array, size, &start, &count, 1);
    assert(start == 0 && count == 1 && array[0] == 1); 

    fixed_enqueue(array, size, &start, &count, 2);
    assert(start == 0 && count == 2 && array[1] == 2); 

    fixed_enqueue(array, size, &start, &count, 3);
    assert(start == 0 && count == 3 && array[2] == 3); 

    fixed_enqueue(array, size, &start, &count, 4);
    assert(start == 0 && count == 4 && array[3] == 4); 

    fixed_enqueue(array, size, &start, &count, 5);
    assert(start == 0 && count == 5 && array[4] == 5); 

    printf("fixed_enqueue whole array OK\n");

    // Test fixed_enqueue excess elements than it's size
    fixed_enqueue(array, size, &start, &count, 6);

    assert(start == 0 && count == 5 && array[0] == 1); 
    assert(start == 0 && count == 5 && array[1] == 2); 
    assert(start == 0 && count == 5 && array[2] == 3); 
    assert(start == 0 && count == 5 && array[3] == 4); 
    assert(start == 0 && count == 5 && array[4] == 5); 

    printf("fixed_enqueue than size no harm OK\n");

    // Test fixed_dequeue whole queue
    assert(start == 0 && count == 5 && array[start] == 1); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 1 && count == 4 && val == 1); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 2 && count == 3 && val == 2); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 3 && count == 2 && val == 3); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 4 && count == 1 && val == 4); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 0 && count == 0 && val == 5); 

    printf("fixed_dequeue whole queue OK\n");

    // Test fixed_dequeue an empty queue
    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 0 && count == 0 && val == -1);

    printf("fixed_dequeue an empty queue OK\n");

    // Test queue where start != 0
    
    fixed_enqueue(array, size, &start, &count, 1);
    assert(start == 0 && count == 1 && array[0] == 1); 

    fixed_enqueue(array, size, &start, &count, 2);
    assert(start == 0 && count == 2 && array[1] == 2); 

    fixed_enqueue(array, size, &start, &count, 3);
    assert(start == 0 && count == 3 && array[2] == 3); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 1 && count == 2 && val == 1); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 2 && count == 1 && val == 2); 

    fixed_enqueue(array, size, &start, &count, 6);
    assert(start == 2 && count == 2 && array[2] == 3); 
    assert(start == 2 && count == 2 && array[3] == 6); 

    fixed_enqueue(array, size, &start, &count, 7);
    assert(start == 2 && count == 3 && array[2] == 3); 
    assert(start == 2 && count == 3 && array[3] == 6); 
    assert(start == 2 && count == 3 && array[4] == 7); 

    fixed_enqueue(array, size, &start, &count, 8);
    assert(start == 2 && count == 4 && array[2] == 3); 
    assert(start == 2 && count == 4 && array[3] == 6); 
    assert(start == 2 && count == 4 && array[4] == 7); 
    assert(start == 2 && count == 4 && array[0] == 8); 

    fixed_enqueue(array, size, &start, &count, 9);
    assert(start == 2 && count == 5 && array[2] == 3); 
    assert(start == 2 && count == 5 && array[3] == 6); 
    assert(start == 2 && count == 5 && array[4] == 7); 
    assert(start == 2 && count == 5 && array[0] == 8); 
    assert(start == 2 && count == 5 && array[1] == 9); 

    printf("Test fixed_enqueue queue where start != 0 OK\n");

    fixed_enqueue(array, size, &start, &count, 10);
    assert(start == 2 && count == 5 && array[2] == 3); 
    assert(start == 2 && count == 5 && array[3] == 6); 
    assert(start == 2 && count == 5 && array[4] == 7); 
    assert(start == 2 && count == 5 && array[0] == 8); 
    assert(start == 2 && count == 5 && array[1] == 9); 

    printf("Test fixed_enqueue queue with execess elements where start != 0 OK\n");

    // Test fixed_dequeue queue at start != 0
    
    assert(start == 2 && count == 5 && array[2] == 3); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 3 && count == 4 && val == 3); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 4 && count == 3 && val == 6); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 0 && count == 2 && val == 7); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 1 && count == 1 && val == 8); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 2 && count == 0 && val == 9); 

    printf("Test fixed_dequeue where queue where start != 0 OK\n");

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 2 && count == 0 && val == -1); 

    printf("Test fixed_enqueue queue with execess elements where start != 0 OK\n");

    // Test one round one by one

    fixed_enqueue(array, size, &start, &count, 10);
    assert(start == 2 && count == 1 && array[2] == 10); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 3 && count == 0 && val == 10); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 3 && count == 0 && val == -1); 

    fixed_enqueue(array, size, &start, &count, 11);
    assert(start == 3 && count == 1 && array[3] == 11); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 4 && count == 0 && val == 11); 

    fixed_enqueue(array, size, &start, &count, 12);
    assert(start == 4 && count == 1 && array[4] == 12); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 0 && count == 0 && val == 12); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 0 && count == 0 && val == -1); 

    fixed_enqueue(array, size, &start, &count, 12);
    assert(start == 0 && count == 1 && array[0] == 12); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 1 && count == 0 && val == 12); 

    fixed_enqueue(array, size, &start, &count, 13);
    assert(start == 1 && count == 1 && array[1] == 13); 

    fixed_enqueue(array, size, &start, &count, 14);
    assert(start == 1 && count == 2 && array[1] == 13); 
    assert(start == 1 && count == 2 && array[2] == 14); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 2 && count == 1 && val == 13); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 3 && count == 0 && val == 14); 

    fixed_enqueue(array, size, &start, &count, 15);
    assert(start == 3 && count == 1 && array[3] == 15); 

    fixed_enqueue(array, size, &start, &count, 16);
    assert(start == 3 && count == 2 && array[3] == 15); 
    assert(start == 3 && count == 2 && array[4] == 16); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 4 && count == 1 && val == 15); 

    fixed_enqueue(array, size, &start, &count, 17);
    assert(start == 4 && count == 2 && array[4] == 16); 
    assert(start == 4 && count == 2 && array[0] == 17); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 0 && count == 1 && val == 16); 

    fixed_enqueue(array, size, &start, &count, 18);
    assert(start == 0 && count == 2 && array[0] == 17); 
    assert(start == 0 && count == 2 && array[1] == 18); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 1 && count == 1 && val == 17); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 2 && count == 0 && val == 18); 

    val = fixed_dequeue(array, size, &start, &count);
    assert(start == 2 && count == 0 && val == -1); 

    printf("All tests finished\n");
}

void
Run_Queue_Test ()
{
    EC_Test_Print_Header ("Test: ec_queue.h");
    printf ("\n");

    Test_New_Queue ();
    printf ("\n");

    Test_Enqueue_Queue ();
    printf ("\n");

    Test_Dequeue_Queue ();
    printf ("\n");

    Test_Queue_For_Queue ();
    printf ("\n");

    Test_Queue_Copy ();
    printf ("\n");

    EC_Test_Print_Msg ("Test: ec_queue.h", "PASS", __LINE__);
}

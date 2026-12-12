/**
 * @file    FieldTest.c
 *

 * FieldTest module for BattleBoats.
 *
 * @author  Kyle Canepa
 * 
 * Partner: Manav Choudhary
 *
 * @date    26 August 2026
 */

 #include <stdio.h>
 #include "BOARD.h"
 #include "Field.h"

 int main(void){
    BOARD_Init();

    printf("Starting FieldTest...\n");
    //Boat place tester + overlay tester + error message tester
    Field myField, oppField;
    FieldInit(&myField, &oppField);

    FieldAddBoat(&myField, 0, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_SMALL);
    FieldAddBoat(&myField, 1, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_MEDIUM);
    uint8_t overlapResult = FieldAddBoat(&myField, 1, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_HUGE);
    FieldAddBoat(&myField, 0, 6, FIELD_DIR_SOUTH, FIELD_BOAT_TYPE_SMALL);

    //checks if the valid placements really place, and checks if the overlapped placement
    //both fails and if it sends the correct error msg
    if (FieldGetSquareStatus (&myField, 0, 0) == FIELD_SQUARE_SMALL_BOAT &&
        FieldGetSquareStatus (&myField, 1, 0) == FIELD_SQUARE_MEDIUM_BOAT &&
        FieldGetSquareStatus (&myField, 0, 6) == FIELD_SQUARE_SMALL_BOAT &&
        overlapResult == STANDARD_ERROR){
        printf("PASS: Boat Place Success, Overlay Check Success\n");
        }
        else{
            printf("FAIL: Either Boat Place Failed or Overlay Check Failed\n");
        }

        //enemy miss, hit, sink tester
        Field attackField, attackOppField;
        FieldInit(&attackField, &attackOppField);
        FieldAddBoat(&attackField, 0, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_SMALL);

            //empty square test (miss)
        GuessData miss;
        miss.row = 5;
        miss.col = 5;
        FieldRegisterEnemyAttack(&attackField, &miss);

            //enemy hit, small boat (no sink)
        GuessData hit;
        hit.row = 0;
        hit.col = 0;
        FieldRegisterEnemyAttack (&attackField, &hit);

            //enemy sink
        GuessData sink1, sink2;
        sink1.row = 0;
        sink1.col = 1;
        FieldRegisterEnemyAttack(&attackField, &sink1);

        sink2.row = 0;
        sink2.col = 2;
        FieldRegisterEnemyAttack(&attackField, &sink2);

        if (miss.result == RESULT_MISS && 
            hit.result == RESULT_HIT && 
            sink2.result == RESULT_SMALL_BOAT_SUNK){
           printf("PASS: miss, hit and sink worked\n"); 
        }
        else{
            printf("FAIL: either miss, hit, or sink failed\n");
        }



        //FieldAiDecideGuess tester
        Field guessOppField, dummyMine;
        FieldInit(&dummyMine, &guessOppField);

        GuessData first = FieldAIDecideGuess(&guessOppField);

        //marking that first shot as guessed to see if it picks the same spot
        guessOppField.grid[first.row][first.col] = FIELD_SQUARE_HIT;

        GuessData second = FieldAIDecideGuess(&guessOppField);

        if (first.row != second.row || first.col != second.col){
            printf("PASS: FieldAIDecideGuess worked, didn' repeat\n");
        }
        else {
            printf("FAIL: FieldAIDecideGuess repeated guesses");
        }



    while (1){

    }
    return 0;
 }
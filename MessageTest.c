/**
 * @file    MessageTest.c
 *

 * MessageTest module for BattleBoats.
 *
 * @author  Kyle Canepa
 * 
 * Partner: Manav Choudhary
 *
 * @date    26 August 2026
 */

 #include <stdio.h>
 #include <string.h>
 #include "BOARD.h"
 #include "Message.h"
 #include "BattleBoats.h"

 int main(void){
    BOARD_Init();

    printf("Starting MessageTest...\n");



    //checksum tester
    uint8_t checksum = Message_CalculateChecksum("CAT");
    uint8_t checksum2 = Message_CalculateChecksum("CHA,43182");
    if (checksum == 0x56){
        printf("PASS: checksum of \"CAT\" was 0x%02X as expected\n", checksum);
    }
    else{
        printf("FAIL: checksum of \"CAT\" was 0x%02X, expected 0x56\n", checksum);

    }
    if (checksum2 == 0x5A){
        printf("PASS: checksum of \"CHA,43182\" was 0x%02X as expected\n", checksum2);
    }
    else{
        printf("FAIL: checksum of \"CHA,43182\" was 0x%02X, expected 0x5A\n", checksum2);

    }



    //encode tester
    Message chaMsg;
    chaMsg.type = MESSAGE_CHA;
    chaMsg.param0 = 43182;
    char encoded[MESSAGE_MAX_LEN];
    int len = Message_Encode(encoded, chaMsg);

    printf("Encoded CHA message: %s", encoded);
    printf("Encoded length: %d\n", len);

    if (strcmp(encoded, "$CHA,43182*5A\r\n") == 0){
        printf("PASS: CHA Encode Success \n");
    }
    else{
        printf("FAIL: CHA Encode Error\n");
    }

    Message shoMsg;
    shoMsg.type = MESSAGE_SHO;
    shoMsg.param0 = 4;
    shoMsg.param1 = 8;
    char encodedSho[MESSAGE_MAX_LEN];
    Message_Encode(encodedSho, shoMsg);

    printf("Encoded SHO message: %s", encodedSho);

    if (strcmp(encodedSho, "$SHO,4,8*58\r\n") == 0){
        printf("PASS: SHO Encode Success\n");
    }
    else{
        printf("FAIL: SHO Encode Error\n");
    }

    Message resMsg;
    resMsg.type = MESSAGE_RES;
    resMsg.param0 = 4;
    resMsg.param1 =8;
    resMsg.param2 = 1;
    char encodedRes[MESSAGE_MAX_LEN];
    Message_Encode(encodedRes, resMsg);

    printf("Encoded RES message: %s", encodedRes);

    if (strcmp(encodedRes, "$RES,4,8,1*55\r\n") == 0){
        printf("PASS: RES Encode Success\n");
    }
    else{
        printf("FAIL: RES Encode Error");
    }



    //decoder tests
    const char *validCha = "$CHA,43182*5A\r\n";
    BB_Event decodedEvent;
    int i;

    for (i=0; i < strlen(validCha); i++){
        Message_Decode(validCha[i], &decodedEvent);
    }
    if(decodedEvent.type == BB_EVENT_CHA_RECEIVED && decodedEvent.param0== 43182){
        printf("PASS: CHA Decode Success\n");
    }
    else{
        printf("FAIL: CHA Decode gave type=%d, param0=%d\n", 
            decodedEvent.type, decodedEvent.param0);
    }
            //bad checksum error checker
    const char *badChecksum = "$CHA,43182*00\r\n";
    BB_Event badEvent;

    for (int j=0; j < strlen(badChecksum); j++){
        Message_Decode(badChecksum[j], &badEvent);
    }

    if (badEvent.type == BB_EVENT_ERROR){
        printf("PASS: Decode Error Triggered Successfull, param0=%d\n", badEvent.param0);
    }
    else{
        printf("FAIL: Decode Error Not Caught, got type=%d\n", badEvent.type);
    }

    



    while (1){
        






    }
    return 0;
 }
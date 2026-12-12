/**
 * @file    Negotiation.c
 *

 * Negotiation module for BattleBoats.
 *
 * @author  Kyle Canepa
 * 
 * Partner: Manav Choudhary
 *
 * @date    20 August 2026
 */

#include "Negotiation.h"

//hash = A^2 mod 0xBEEF



NegotiationData NegotiationHash(NegotiationData secret){
    uint32_t Squared = secret*secret;
    uint32_t commitment = Squared%PUBLIC_KEY;
    return commitment;
}



//Check if the hashed number that was sent was valid
int NegotiationVerify(NegotiationData secret, NegotiationData commitment){
    if (NegotiationHash(secret) == commitment){
        return 1;
    }
    return 0;
}



//XOR the two numbers, count the 1's. if the number of 1's is odd, Heads
NegotiationOutcome NegotiateCoinFlip(NegotiationData A,NegotiationData B){
    uint16_t outcome = A^B;
    int parity = 0;
    for (int i = 0;i < 16;i++){
        if ((outcome & 1) == 1){
            parity++;
        }
        outcome >>= 1;
    }
    if (parity%2 == 0){
        return TAILS;
    }
    return HEADS;
}
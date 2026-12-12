/**
 * @file    Agent.c
 *

 * Agent module for BattleBoats.
 *
 * @author  Kyle Canepa
 *
 * Partner: Manav Choudhary
 *
 * @date    22 August 2026
 */

#include "Agent.h"
#include "Field.h"
#include "Negotiation.h"
#include <stdlib.h>
#include "FieldOled.h"
#include <Oled.h>
#include <BOARD.h>
#include <stdio.h>

static AgentState currentState;
static uint16_t turnCount;
static Field ownField;
static Field oppField;
static NegotiationData ownSecret;
static NegotiationData oppHashed;
static NegotiationData oppSecret;

void AgentInit(void)
{
    turnCount = 0;
    currentState = AGENT_STATE_START;
    FieldInit(&ownField, &oppField);

    OLED_Clear(OLED_COLOR_BLACK);
    OLED_DrawString("BATTLEBOATS:\n\nPress BTN4 to begin\nor wait for PLAYER2.");
    OLED_Update();
}

void AgentSetState(AgentState newState)
{
    currentState = newState;
}

AgentState AgentGetState(void)
{
    return currentState;
}

Message AgentRun(BB_Event event)
{
    //Error checker
    if(event.type == BB_EVENT_ERROR){
        OLED_Clear(OLED_COLOR_BLACK);
        OLED_DrawString("ERROR FOUND\nPLEASE RESET");
        OLED_Update();
    }

    // checker for hitting reset in cases other than the end case, during the game
    if (event.type == BB_EVENT_RESET_BUTTON)
    {
        AgentSetState(AGENT_STATE_START);
        turnCount = 0;
        FieldInit(&ownField, &oppField);

        OLED_Clear(OLED_COLOR_BLACK);
        OLED_DrawString("BATTLEBOATS:\n\nPress BTN4 to begin\nor wait for PLAYER2.");
        OLED_Update();

        Message empty;
        empty.type = MESSAGE_NONE;
        empty.param0 = 0;
        empty.param1 = 0;
        empty.param2 = 0;
        return empty;
    }
    switch (currentState)
    {
    case AGENT_STATE_START:
        if (event.type == BB_EVENT_START_BUTTON)
        {
            //Send the hashed secret when the game starts
            AgentSetState(AGENT_STATE_CHALLENGING);
            ownSecret = rand() & 0xFFFF;
            NegotiationData hashedSecret = NegotiationHash(ownSecret);


            Message response;
            response.type = MESSAGE_CHA;
            response.param0 = hashedSecret;
            response.param1 = 0;
            response.param2 = 0;

            FieldInit(&ownField, &oppField);
            FieldAIPlaceAllBoats(&ownField);
            FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_NONE, turnCount);

            return response;
        }
        if (event.type == BB_EVENT_CHA_RECEIVED)
        {
            AgentSetState(AGENT_STATE_ACCEPTING);
            ownSecret = rand() & 0xFFFF;
            oppHashed = event.param0;

            Message response;
            response.type = MESSAGE_ACC;
            response.param0 = ownSecret;
            response.param1 = 0;
            response.param2 = 0;

            FieldInit(&ownField, &oppField);
            FieldAIPlaceAllBoats(&ownField);
            FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_NONE, turnCount);

            return response;
        }
        break;

    case AGENT_STATE_CHALLENGING:
        if (event.type == BB_EVENT_ACC_RECEIVED)
        {
            NegotiationData oppB = event.param0;

            //send the reveal message to decide who goes first
            Message reveal;
            reveal.type = MESSAGE_REV;
            reveal.param0 = ownSecret;
            reveal.param1 = 0;
            reveal.param2 = 0;

            NegotiationOutcome result = NegotiateCoinFlip(ownSecret, oppB);
            if (result == HEADS)
            {
                AgentSetState(AGENT_STATE_WAITING_TO_SEND);
                FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_MINE, turnCount);
            }
            else
            {
                AgentSetState(AGENT_STATE_DEFENDING);
                FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_THEIRS, turnCount);
            }
            return reveal;
        }
        break;

    case AGENT_STATE_ACCEPTING:
        if (event.type == BB_EVENT_REV_RECEIVED)
        {
            oppSecret = event.param0;
            if (NegotiationVerify(oppSecret, oppHashed))
            {
                NegotiationOutcome flipper = NegotiateCoinFlip(oppSecret, ownSecret);
                if (flipper == TAILS)
                {
                    //if the coinglip is one, immediatly send off the first shot of the game
                    AgentSetState(AGENT_STATE_ATTACKING);
                    GuessData guess = FieldAIDecideGuess(&oppField);
                    FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_MINE, turnCount);

                    Message shot;
                    shot.type = MESSAGE_SHO;
                    shot.param0 = guess.row;
                    shot.param1 = guess.col;
                    shot.param2 = 0;

                    return shot;
                    
                }
                else
                {
                    AgentSetState(AGENT_STATE_DEFENDING);
                    FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_THEIRS, turnCount);
                }
            }
            else
            {
                FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_NONE, turnCount);
                AgentSetState(AGENT_STATE_END_SCREEN);
            }
        }
        break;

    case AGENT_STATE_ATTACKING:
        if (event.type == BB_EVENT_RES_RECEIVED)
        {
            GuessData result;

            result.row = event.param0;
            result.col = event.param1;
            result.result = event.param2;

            FieldUpdateKnowledge(&oppField, &result);

            //Win checker and display
            if (FieldGetBoatStates(&oppField) == 0)
            {
                FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_NONE, turnCount);
                AgentSetState(AGENT_STATE_END_SCREEN);
                OLED_Clear(OLED_COLOR_BLACK);
                OLED_DrawString("YOU WIN!");
                OLED_Update();

            }
            else
            {
                AgentSetState(AGENT_STATE_DEFENDING);
                FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_THEIRS, turnCount);
            }
        }
        break;

    case AGENT_STATE_DEFENDING:
        if (event.type == BB_EVENT_SHO_RECEIVED)
        {
            GuessData incoming;
            incoming.row = event.param0;
            incoming.col = event.param1;

            // Check if the enemy attack hit a boat
            FieldRegisterEnemyAttack(&ownField, &incoming);

            // send back a result message to report what happened
            Message result;
            result.type = MESSAGE_RES;
            result.param0 = incoming.row;
            result.param1 = incoming.col;
            result.param2 = incoming.result;

            // Loss checker and loss display
            if (FieldGetBoatStates(&ownField) == 0)
            {
                FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_NONE, turnCount);
                AgentSetState(AGENT_STATE_END_SCREEN);
                OLED_Clear(OLED_COLOR_BLACK);
                OLED_DrawString("YOU LOSE!");
                OLED_Update();

            }
            else
            {
                AgentSetState(AGENT_STATE_WAITING_TO_SEND);
                FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_MINE, turnCount);
            }
            return result;
        }
        break;

    case AGENT_STATE_WAITING_TO_SEND:
        if (event.type == BB_EVENT_MESSAGE_SENT)
        {
            turnCount++;

            //Load up a shot and send a SHO message
            GuessData guess = FieldAIDecideGuess(&oppField);
            Message shot;

            shot.type = MESSAGE_SHO;
            shot.param0 = guess.row;
            shot.param1 = guess.col;
            shot.param2 = 0;

            AgentSetState(AGENT_STATE_ATTACKING);
            FieldOledDrawScreen(&ownField, &oppField, FIELD_OLED_TURN_MINE, turnCount);
            return shot;
        }
        break;

    case AGENT_STATE_END_SCREEN:
        if (event.type == BB_EVENT_RESET_BUTTON)
        {
            AgentSetState(AGENT_STATE_START);
            turnCount = 0;
        }

        break;

    default:

        break;
    }
    Message empty;
    empty.type = MESSAGE_NONE;
    empty.param0 = 0;
    empty.param1 = 0;
    empty.param2 = 0;
    return empty;
}

# Battleboats on STM32 (my contributions)

## What this is
A two-player Battleboats game that ran across two STM32
microcontrollers, built for ECE 13, Summer/2026.
This repo has only the parts I wrote. It won't build or play
as a full game on its own.

## Why it's incomplete
This was a team project, i'm only
including my files. The rest (and the course-provided
libraries) aren't mine to publish.

## What I built
- Negotiation - Decides who goes first using encrypted and public keys to decide a coinflip
- Agent - The main state machine for turns 
- FieldTest / NegotiationTest - Small test files to test my partner's code 

## How it fits in the full system
My partner wrote Message.c and Field.c, files that read, packaged, and sent the messages between
the two controllers, as well as setup the board on the controller's screen and marked hits and misses.
Negotation would generate a fair coinflip and decide who went first, sending those messages using Message.c.
depending on messages, Agent.c would decide the next action and dealt with the win/loss conditions

## Skills used
C, STM32 F411

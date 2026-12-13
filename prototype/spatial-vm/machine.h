#pragma once 
#include "arena.h"
#include <stdint.h>
#include <stdlib.h>


typedef enum {
    OP_NOP,
    OP_HALT,
    INT_ADD,
    ASSIGN,
    CALL,
    RETURN
  
} Opcode;



typedef struct {
    uint32_t value;
    bool indirect;
} Result;

typedef struct {
  //    CodeCell *code;
  Arena* arena;
    size_t code_count;
    size_t cursor;
    bool halted;
  Result result;
} Machine;



void machine_step(Machine *m);

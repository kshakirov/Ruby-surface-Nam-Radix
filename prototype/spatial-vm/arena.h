#pragma  once
#include <inttypes.h>

typedef struct {
    uint8_t opcode;
    uint8_t flags;
    uint32_t op1;
    uint32_t op2;
    uint32_t op3;
} CodeCell;


typedef  struct{
  uint64_t value;
}VarSlot;


typedef struct {
  CodeCell * code;
  VarSlot* var;
  }Arena;

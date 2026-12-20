#pragma  once
#include <inttypes.h>
#include <stddef.h>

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

typedef struct{
    uint32_t return_offset;
    uint32_t code_offset;
} ContCell;


typedef struct {
  CodeCell * code;
  VarSlot* var;
  ContCell* cont;
  size_t contCell_cursor;
  size_t contCell_size;
  }Arena;

#include "../arena.h"
#include "../machine.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static Result run(CodeCell *code, size_t count, VarSlot *vars, ContCell* conts, size_t cursor)
{
  Arena arena = {.code = code, .var = vars, .cont=conts};
    Machine m = {.arena = &arena, .code_count = count};
    m.cursor = cursor;
    while (!m.halted)
        machine_step(&m);
    return m.result;
}

void test_const_method(){
      CodeCell code[] = {
        {.opcode = ASSIGN, .op1 = 5, .op2 = 0},
	{.opcode = RETURN, .op1 = 0, .op2 = 0},
	{.opcode = CALL, .op1 = 0, .op2 = 0},
	{.opcode = ASSIGN, .op1 = 0, .op2 = 0},
	{.opcode = OP_HALT},
    };
    VarSlot vars[1] = {0};
    ContCell conts[1]={};
    
    Result result = run(code, sizeof code / sizeof code[0], vars, conts, 2);
}

int main(void){
  printf("Working with methods\n");
  test_const_method();
}

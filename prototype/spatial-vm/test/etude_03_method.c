#include "../arena.h"
#include "../machine.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
static Result run(CodeCell *code, size_t count, VarSlot *vars, ContCell* conts, size_t cursor)
{
  Arena arena = {.code = code, .var = vars, .cont=conts, .contCell_cursor=0, .contCell_size=1000};
    Machine m = {.arena = &arena, .code_count = count};
    m.cursor = cursor;
    while (!m.halted)
        machine_step(&m);
    return m.result;
}

void test_const_method(){
      CodeCell code[] = {
	{.opcode = INT_ADD, .op1 = 6, .op2 = 3},
	{.opcode = RETURN, .op1 = 0, .op2 = 0},
	{.opcode = CALL, .op1 = 0, .op2 = 0},
	{.opcode = ASSIGN, .flags =8, .op1 = 1},
        {.opcode = INT_ADD, .op1 = 5, .op2 = 2},
	{.opcode = RETURN, .op1 = 0, .op2 = 0},
	{.opcode = CALL, .op1 = 2, .op2 = 0},
	{.opcode = ASSIGN, .flags =8, .op1 = 0},
	{.opcode = OP_HALT},
    };
    VarSlot vars[2] = {0};
    ContCell conts[1000]={};
    printf("vars[1] before %"PRIu64"\n", vars[0].value);
    Result result = run(code, sizeof code / sizeof code[0], vars, conts, 6);
    printf("vars[1] after %"PRIu64"\n", vars[0].value);
    assert(vars[0].value==7);
    
}

int main(void){
  printf("Working with methods\n");
  test_const_method();
}

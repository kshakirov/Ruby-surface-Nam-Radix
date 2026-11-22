
#include <stddef.h>
#include <stdio.h>

#include "machine.h"
#include "arena.h"
#include <assert.h>
int main(void)

 
{
    CodeCell code[] = {
        {.opcode = OP_NOP},
        {.opcode = OP_NOP},
	{.opcode = INT_ADD,.op1=3,.op2=5},
	{.opcode = ASSIGN,.op1=3,.op2=0},

	
        {.opcode = OP_HALT}
    };
    VarSlot vars[64] ;

    Arena arena;
    arena.code = code;
    arena.var = vars;
    Machine machine = {
        .arena = &arena,
        .code_count = sizeof code / sizeof code[0],
        .cursor = 0,
        .halted = false
    };

    while (!machine.halted) {
        machine_step(&machine);
    }
    assert(vars[0].value == 3);
    printf("HALT at cursor = %zu, result is %lu\n", machine.cursor, machine.result.value);
    return 0;
}

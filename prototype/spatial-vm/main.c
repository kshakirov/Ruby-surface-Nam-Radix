#include <stddef.h>
#include <stdio.h>

#include "machine.h"

int main(void)
{
    CodeCell code[] = {
        {.opcode = OP_NOP},
        {.opcode = OP_NOP},
	{.opcode = INT_ADD,.op1=3,.op2=5},
        {.opcode = OP_HALT}
    };

    Machine machine = {
        .code = code,
        .code_count = sizeof code / sizeof code[0],
        .cursor = 0,
        .halted = false
    };

    while (!machine.halted) {
        machine_step(&machine);
    }
    printf("HALT at cursor = %zu, result is %lu\n", machine.cursor, machine.result.value);
    return 0;
}

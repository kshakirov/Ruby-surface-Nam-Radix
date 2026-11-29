#include "../arena.h"
#include "../machine.h"
#include <assert.h>


void test_assign_literal(void);
void test_assign_result(void);
void test_assign_variable(void);
void test_add_one_variable(void);
void test_add_two_variables(void);
void test_variable_update(void);
void test_chained_assignment(void);
void test_multiple_assignment(void);

static Result run(CodeCell *code, size_t count, VarSlot *vars)
{
    Arena arena = {.code = code, .var = vars};
    Machine m = {.arena = &arena, .code_count = count};

    while (!m.halted)
        machine_step(&m);
    return m.result;
}

void test_assign_literal(void)
{
    CodeCell code[] = {
        {.opcode = ASSIGN, .op1 = 5, .op2 = 0},
        {.opcode = OP_HALT},
    };
    VarSlot vars[1] = {0};
    Result result = run(code, sizeof code / sizeof code[0], vars);
    assert(vars[0].value == 5 && result.value == 5);
}

int main(void)
{
    test_assign_literal();
}

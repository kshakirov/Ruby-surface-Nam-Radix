#include "arena.h"
#include "machine.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

void machine_step(Machine *m )
{
    assert(m != NULL);
    assert(!m->halted);
    printf("cursor is %d code count is %d\n", m->cursor,  m->code_count );
    assert(m->cursor < m->code_count);

    CodeCell *cell = &m->arena->code[m->cursor];

    switch (cell->opcode) {
    case OP_NOP:
        ++m->cursor;
        break;

    case OP_HALT:
        m->halted = true;
        break;
    case INT_ADD:{
      if(cell->flags == 0){
	m->result.value =         cell->op1 + cell->op2;
	m->result.indirect = false;
      }
      m->cursor++;
      break;
    }
    case ASSIGN:{
      //here will be De Brujn varibales
      if(cell->flags == 0){
	m->arena->var[cell->op1 + cell->op2 ].value = cell->op3;
      }
      m->cursor++;
      break;
    }
    default:
        assert(!"Unknown opcode");
    }
}

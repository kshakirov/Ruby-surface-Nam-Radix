#include "arena.h"
#include "machine.h"

#include <assert.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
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
      //result must be always updated
      if(cell->flags == 0){
	m->result.value =         cell->op1 + cell->op2;
	m->result.indirect = false;
      }
      m->cursor++;
      break;
    }
    case ASSIGN:{
      //immediate value de Brujn 
      if(cell->flags == 0){
	m->arena->var[cell->op2 ].value = cell->op1;
	m->result.value =cell->op1;
      }else if (cell->flags == 8){
	m->arena->var[cell->op2 ].value = m->result.value;
	
      }else {
	fprintf(stderr, "Assign: flag %d is not supported \n", cell->flags);
      }
      m->cursor++;
      break;
    }
    case CALL:{
      size_t cont_cursor = m->arena->contCell_cursor ;
      m->arena->cont[cont_cursor].code_offset = cell->op1;
      m->arena->cont[cont_cursor].return_offset =m->cursor + 1;
      m->cursor  = cell->op1;
      m->arena->contCell_cursor += 1;
      
      break;
    }
    case RETURN:{
      size_t cont_cursor = m->arena->contCell_cursor  ;
      if (cont_cursor > 0){
	cont_cursor -= 1;
	m->arena->contCell_cursor -= 1;
      }
      m->cursor = m->arena->cont[cont_cursor].return_offset;
      break;
    }
    default:
        assert(!"Unknown opcode");
    }
}

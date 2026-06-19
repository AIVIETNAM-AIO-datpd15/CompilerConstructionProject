/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */

#include <stdio.h>
#include "reader.h"
#include "codegen.h"  

#define CODE_SIZE 10000
extern SymTab* symtab;

extern Object* readiFunction;
extern Object* readcFunction;
extern Object* writeiProcedure;
extern Object* writecProcedure;
extern Object* writelnProcedure;

CodeBlock* codeBlock;

void genVariableAddress(Object* var) {
  int levelDifference = 0;
  Scope* current = symtab->currentScope;
  Scope* target = NULL;
  
  if (var->kind == OBJ_VARIABLE) {
    target = var->varAttrs->scope;
  } else if (var->kind == OBJ_PARAMETER) {
    target = var->paramAttrs->scope;
  } else if (var->kind == OBJ_FUNCTION) {
    target = var->funcAttrs->scope;
  }
  
  while (current != target && current != NULL) {
    levelDifference++;
    current = current->outer;
  }

  if (var->kind == OBJ_VARIABLE) {
    genLA(levelDifference, VARIABLE_OFFSET(var));
  } else if (var->kind == OBJ_PARAMETER) {
    if (var->paramAttrs->kind == PARAM_VALUE) {
      genLA(levelDifference, PARAMETER_OFFSET(var));
    } else {
      genLV(levelDifference, PARAMETER_OFFSET(var));
    }
  } else if (var->kind == OBJ_FUNCTION) {
    genLA(levelDifference, RETURN_VALUE_OFFSET);
  }
}

void genVariableValue(Object* var) {
  int levelDifference = 0;
  Scope* current = symtab->currentScope;
  Scope* target = NULL;
  
  if (var->kind == OBJ_VARIABLE) {
    target = var->varAttrs->scope;
  } else if (var->kind == OBJ_PARAMETER) {
    target = var->paramAttrs->scope;
  } else if (var->kind == OBJ_FUNCTION) {
    target = var->funcAttrs->scope;
  }
  
  while (current != target && current != NULL) {
    levelDifference++;
    current = current->outer;
  }

  if (var->kind == OBJ_VARIABLE) {
    genLV(levelDifference, VARIABLE_OFFSET(var));
  } else if (var->kind == OBJ_PARAMETER) {
    if (var->paramAttrs->kind == PARAM_VALUE) {
      genLV(levelDifference, PARAMETER_OFFSET(var));
    } else {
      genLV(levelDifference, PARAMETER_OFFSET(var));
      genLI();
    }
  } else if (var->kind == OBJ_FUNCTION) {
    genLV(levelDifference, RETURN_VALUE_OFFSET);
  }
}

int isPredefinedFunction(Object* func) {
  return ((func == readiFunction) || (func == readcFunction));
}

int isPredefinedProcedure(Object* proc) {
  return ((proc == writeiProcedure) || (proc == writecProcedure) || (proc == writelnProcedure));
}

void genPredefinedProcedureCall(Object* proc) {
  if (proc == writeiProcedure)
    genWRI();
  else if (proc == writecProcedure)
    genWRC();
  else if (proc == writelnProcedure)
    genWLN();
}

void genPredefinedFunctionCall(Object* func) {
  if (func == readiFunction)
    genRI();
  else if (func == readcFunction)
    genRC();
}

void genLA(int level, int offset) {
  emitLA(codeBlock, level, offset);
}

void genLV(int level, int offset) {
  emitLV(codeBlock, level, offset);
}

void genLC(WORD constant) {
  emitLC(codeBlock, constant);
}

void genLI(void) {
  emitLI(codeBlock);
}

void genINT(int delta) {
  emitINT(codeBlock,delta);
}

void genDCT(int delta) {
  emitDCT(codeBlock,delta);
}

Instruction* genJ(CodeAddress label) {
  Instruction* inst = codeBlock->code + codeBlock->codeSize;
  emitJ(codeBlock,label);
  return inst;
}

Instruction* genFJ(CodeAddress label) {
  Instruction* inst = codeBlock->code + codeBlock->codeSize;
  emitFJ(codeBlock, label);
  return inst;
}

void genHL(void) {
  emitHL(codeBlock);
}

void genST(void) {
  emitST(codeBlock);
}

void genCALL(int level, CodeAddress label) {
  emitCALL(codeBlock, level, label);
}

void genEP(void) {
  emitEP(codeBlock);
}

void genEF(void) {
  emitEF(codeBlock);
}

void genRC(void) {
  emitRC(codeBlock);
}

void genRI(void) {
  emitRI(codeBlock);
}

void genWRC(void) {
  emitWRC(codeBlock);
}

void genWRI(void) {
  emitWRI(codeBlock);
}

void genWLN(void) {
  emitWLN(codeBlock);
}

void genAD(void) {
  emitAD(codeBlock);
}

void genSB(void) {
  emitSB(codeBlock);
}

void genML(void) {
  emitML(codeBlock);
}

void genDV(void) {
  emitDV(codeBlock);
}

void genNEG(void) {
  emitNEG(codeBlock);
}

void genCV(void) {
  emitCV(codeBlock);
}

void genEQ(void) {
  emitEQ(codeBlock);
}

void genNE(void) {
  emitNE(codeBlock);
}

void genGT(void) {
  emitGT(codeBlock);
}

void genGE(void) {
  emitGE(codeBlock);
}

void genLT(void) {
  emitLT(codeBlock);
}

void genLE(void) {
  emitLE(codeBlock);
}

void updateJ(Instruction* jmp, CodeAddress label) {
  jmp->q = label;
}

void updateFJ(Instruction* jmp, CodeAddress label) {
  jmp->q = label;
}

CodeAddress getCurrentCodeAddress(void) {
  return codeBlock->codeSize;
}


void initCodeBuffer(void) {
  codeBlock = createCodeBlock(CODE_SIZE);
}

void printCodeBuffer(void) {
  printCodeBlock(codeBlock);
}

void cleanCodeBuffer(void) {
  freeCodeBlock(codeBlock);
}

int serialize(char* fileName) {
  FILE* f;

  f = fopen(fileName, "wb");
  if (f == NULL) return IO_ERROR;
  saveCode(codeBlock, f);
  fclose(f);
  return IO_SUCCESS;
}

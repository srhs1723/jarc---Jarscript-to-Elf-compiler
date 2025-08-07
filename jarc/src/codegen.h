#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"

// Generates assembly code from the given AST and writes it to the output file.
// Returns 0 on success, -1 on failure.
int generate_code(Program* program, const char* output_filename);

#endif // CODEGEN_H

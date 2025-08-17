#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // for getopt

#include "lexer.h"
#include "parser.h"
#include "codegen.h"

// Function to read a file into a string
char* read_file_to_string(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open input file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char* buffer = malloc(length + 1);
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory for file content\n");
        fclose(file);
        return NULL;
    }

    fread(buffer, 1, length, file);
    buffer[length] = '\0';

    fclose(file);
    return buffer;
}

int main(int argc, char** argv) {
    char* output_filename = "a.out";
    char* input_filename = NULL;
    int opt;

    while ((opt = getopt(argc, argv, "o:")) != -1) {
        switch (opt) {
            case 'o':
                output_filename = optarg;
                break;
            default: /* '?' */
                fprintf(stderr, "Usage: %s [-o output_filename] input_file.jars\n", argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Expected input file after options\n");
        fprintf(stderr, "Usage: %s [-o output_filename] input_file.jars\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    input_filename = argv[optind];

    // Read input file
    char* source = read_file_to_string(input_filename);
    if (source == NULL) {
        exit(EXIT_FAILURE);
    }

    // Lexer
    Lexer* lexer = new_lexer(source);

    // Parser
    Parser* parser = new_parser(lexer);
    Program* program = parse_program(parser);

    if (parser->error_count > 0) {
        fprintf(stderr, "Parser encountered %d errors\n", parser->error_count);
        // print errors
        for (int i = 0; i < parser->error_count; i++) {
            fprintf(stderr, "  - %s\n", parser->errors[i]);
        }
        exit(EXIT_FAILURE);
    }

    // Code Generator
    char asm_filename[256];
    snprintf(asm_filename, sizeof(asm_filename), "%s.s", output_filename);
    if (generate_code(program, asm_filename) != 0) {
        fprintf(stderr, "Code generation failed\n");
        exit(EXIT_FAILURE);
    }

    // Assemble and link
    char obj_filename[256];
    snprintf(obj_filename, sizeof(obj_filename), "%s.o", output_filename);

    char command[512];
    // Assemble with nasm
    snprintf(command, sizeof(command), "nasm -f elf64 -o %s %s", obj_filename, asm_filename);
    printf("Executing: %s\n", command);
    if (system(command) != 0) {
        fprintf(stderr, "Assembly failed\n");
        exit(EXIT_FAILURE);
    }

    // Link with ld
    snprintf(command, sizeof(command), "ld --verbose -e main -o %s %s -lc --dynamic-linker /lib64/ld-linux-x86-64.so.2", output_filename, obj_filename);
    printf("Executing: %s\n", command);
    if (system(command) != 0) {
        fprintf(stderr, "Linking failed\n");
        exit(EXIT_FAILURE);
    }

    // Clean up intermediate files
    // remove(asm_filename);
    remove(obj_filename);


    // Free memory
    free(source);
    free_lexer(lexer);
    free_parser(parser);
    free_program(program);

    printf("Compilation successful. Executable created: %s\n", output_filename);

    return 0;
}

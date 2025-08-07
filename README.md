# Jarc Compiler

Jarc is a simple compiler for a custom language called Jarscript. It is written in C and compiles Jarscript code to x86-64 ELF executables for Linux.

## Language

Jarscript is a custom language with a syntax that is a mix of C, Python, and Java.
Currently, it only supports a `print` function to print numbers.

**Example:**
```jars
// file: examples/hello.jars
print(42);
```

## Building the Compiler

To build the `jarc` compiler, you need `gcc` and `nasm` installed.
Then, simply run `make`:
```bash
make
```
This will create the `jarc_compiler` executable in the root directory.

## Using the Compiler

To compile a Jarscript file, use the `jarc_compiler` executable:
```bash
./jarc_compiler <input_file.jars> -o <output_executable>
```
**Example:**
```bash
./jarc_compiler jarc/examples/hello.jars -o hello
```
This will create a `hello` executable. Running it will print the number from the `print` statement to the console.
```bash
./hello
42
```

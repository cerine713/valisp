# Vaλisp

Vaλisp is a Lisp interpreter developed in C as part of the L2 Computer Science coursework at Université Côte d'Azur.

The project progressively covers memory management, Lisp data types, environments, garbage collection, interpretation, parsing, primitives, special forms, lambda functions and macros.

## Features

- Custom memory allocator
- Dynamic memory management
- Lisp data types and representations
- Environment management
- Garbage collection
- Lisp primitives
- Special forms
- Lambda functions
- Macros
- Lisp interpreter
- Lisp parser
- Interactive REPL
- Automated tests

## Technologies

- C
- Make
- Lisp / Vaλisp
- Git / GitHub

## Build and Run

Compile the project with:

bash
make

Then run:

./valisp

On Windows, the project can be compiled and executed using a compatible Unix-like environment such as WSL.

Project Structure

The project is organized into several components:

allocateur.c/.h — memory allocator
memoire.c/.h — memory management
types.c/.h — Lisp data types
primitives.c/.h — primitive operations
environnement.c/.h — environment management
interpreteur.c/.h — interpreter
parseur.c/.h — parser
valisp.c/.h — core Valisp functionality
images_test/ — test memory images
test.val / exo.val — Lisp test programs
My Contributions

I implemented several core components of the interpreter throughout the different stages of the project, including:

Memory allocator
Memory management
Environment management
Error handling
Lisp interpreter
Parser
Primitive operations
Valisp core components
Academic Context

This project was developed as part of the L2 Computer Science curriculum at Université Côte d'Azur.

The repository is currently private.





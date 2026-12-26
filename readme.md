# xsh

A small unix shell written from scratch in C++ to learn how processes and
file descriptors work.

```
xsh> echo hi > fruit.txt
xsh> echo apple >> fruit.txt
xsh> sort < fruit.txt
apple
hi
```

## Features

- Runs any program on your `PATH`
- Redirects: `>`, `>>` and `<`, with or without spaces
- Double quotes: `echo "a   b"`
- Built-ins: `cd` and `exit`
- Syntax errors that don't close the shell

## How it works

```
input → tokenizer → parser → fork → redirects → execvp
```

1. The **tokenizer** splits the line into words and operators.
2. The **parser** turns those into a `Command`: arguments, input file, output file.
3. The shell **forks**. The child points its input or output at the files with
   `dup2`, then becomes the program with `execvp`. The parent waits.


## Build and run

```bash
git clone https://github.com/miraskbk/xsh.git
cd xsh
cmake -B build
cmake --build build
./build/xsh
```

## Not done yet

- [ ] Pipes 
- [ ] ctrl + c

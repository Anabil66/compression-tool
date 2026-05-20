# DEFLATE

Command line compression tool using DEFLATE and a custom archive format (`.mzp`).

---

# Build

Requires:
- `g++`
- C++17 support

## Using Makefile

```bash
make
```

## Manual Build

If your environment does not support Makefiles:

### Object File Compilation

```bash
g++ -std=c++17 -Iinclude -c src/lempel_ziv.cpp -o build/lempel_ziv.o

g++ -std=c++17 -Iinclude -c src/token_encoder.cpp -o build/token_encoder.o

g++ -std=c++17 -Iinclude -c src/bitwriter.cpp -o build/bitwriter.o
```

### Build Compress Executable

```bash
g++ -std=c++17 -Iinclude src/compress.cpp \
build/lempel_ziv.o \
build/token_encoder.o \
build/bitwriter.o \
-o bin/compress.exe
```

### Build Decompress Executable

```bash
g++ -std=c++17 -Iinclude src/decompress.cpp \
build/lempel_ziv.o \
build/token_encoder.o \
build/bitwriter.o \
-o bin/decompress.exe
```

---

## Simpler Build

### Compress

```bash
g++ -std=c++17 -Iinclude \
src/compress.cpp \
src/lempel_ziv.cpp \
src/token_encoder.cpp \
src/bitwriter.cpp \
-o bin/compress.exe
```

### Decompress

```bash
g++ -std=c++17 -Iinclude \
src/decompress.cpp \
src/lempel_ziv.cpp \
src/token_encoder.cpp \
src/bitwriter.cpp \
-o bin/decompress.exe
```

---

# Usage

## Windows

Add:

```txt
.../DEFLATE/bin
```

to your system environment variables.

Otherwise, you must be inside:

```txt
.../DEFLATE/bin
```

to run the executables.

Executables should be run as:

```bash
./compress.exe
./decompress.exe
```

---

## Help Command

### Compress

```bash
compress help
```

Output:

```txt
Usage: compress <source> <destination>

Arguments:

source:
    path to the file/directory to compress

destination:
    path to directory where output will be written

    use . for current directory
```

---

### Decompress

```bash
decompress help
```

Output:

```txt
Usage: decompress <source> <destination>

Arguments:

source:
    path to the .mzp file to decompress

destination:
    path to the directory where file will be extracted

    use . for current directory
```

---

## Important

Always enclose paths in double quotes:

```bash
"./path/to/file"
```

to avoid path parsing issues.

---

# Project Structure

```txt
include/
│
├── bitwriter.hpp
├── lempel_ziv.hpp
├── minheap.hpp
└── token_encoder.hpp

src/
│
├── bitwriter.cpp
├── compress.cpp
├── decompress.cpp
├── lempel_ziv.cpp
└── token_encoder.cpp
```

---

# Future Improvements

- Canonical Huffman encoding for LZ tokens
- Better token parsing system
- Lazy matching for LZ encoding optimization
- Streaming decompression improvements
- Better archive metadata handling

---

# Author

Anabil Roy
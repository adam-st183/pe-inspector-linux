# peinsp

A simple, dependency-free PE file inspector written in C (by me) that parses and displays DOS, COFF/PE, and Optional headers (PE32 and PE32+).
I have tested this on multiple Windows components (like ntoskrnl.exe) as well as PE files from a hobby OS of mine.  

### Features

DOS Header Parsing: Displays magic bytes, page counts, relocation info, and the e_lfanew offset.

COFF/PE Header Parsing: Identifies target architecture (Intel 386, AMD64), section count, timestamps, and file characteristics.

Optional Header Support: Automatically detects and formats both PE32 (32-bit) and PE32+ (64-bit) headers.

### Build:
##### (requires clang):

```
make 
```

### To install:
##### (installs binary to /usr/local/bin)

```
sudo make install 
```

### To uninstall:

```
sudo make uninstall
```

### Usage:

##### If installed system-wide:

```
peinsp <path/to/pe/file>
```

##### Or run directly from the build directory:

```
./peinsp <path/to/pe/file>
```

### Example Output:

##### PE32 (32-bit)

```
PE Inspector:

========== DOS HEADER ==========
Magic:                 0x<hex>
Bytes on Last Page:    <u16>
Pages in File:         <u16>
Relocations:           <u16>
Size of Header:        <u16>
Min Extra Paragraphs:  <u16>
Max Extra Paragraphs:  <u16>
Initial SS Value:      0x<hex>
Initial SP Value:      0x<hex>
Checksum:              0x<hex>
Initial IP Value:      0x<hex>
Initial CS Value:      0x<hex>
Relocation Table Addr: 0x<hex>
Overlay Number:        <u16>
OEM Identifier:        <u16>
OEM Info:              <u16>
New EXE Header Addr:   0x<hex>


========== PE HEADER ===========
Signature:             0x<hex>
Machine Arch:          <Intel 386 | AMD64 | Unknown (0x<hex>)>
Number of Sections:    <u16>
Timestamp:             <u32>
Symbol Table:          0x<hex>
Number of Symbols:     <u32>
Optional Header Size:  <u16>
Characteristics:       0x<hex>


======= OPTIONAL HEADER (PE32) =======
Magic:                   PE32 Format (0x<hex>)
Major Linker Version:    <u8>
Minor Linker Version:    <u8>
Size of Code:            <u32>
Size of Init Data:       <u32>
Size of Uninit Data:     <u32>
Address of Entry Point:  0x<hex>
Base of Code:            0x<hex>
Base of Data:            0x<hex>
Image Base:              0x<hex>
Section Alignment:       <u32>
File Alignment:          <u32>
Major OS Version:        <u16>
Minor OS Version:        <u16>
Major Image Version:     <u16>
Minor Image Version:     <u16>
Major Subsystem Version: <u16>
Minor Subsystem Version: <u16>
Size of Image:           <u32>
Size of Headers:         <u32>
Subsystem:               <u16>



PE32+ (64-bit)

For PE32+ binaries, the optional header block omits Base of Data and prints a 64-bit Image Base:

====== OPTIONAL HEADER (PE32+) =======
Magic:                   PE32+ Format (0x<hex>)
Major Linker Version:    <u8>
Minor Linker Version:    <u8>
Size of Code:            <u32>
Size of Init Data:       <u32>
Size of Uninit Data:     <u32>
Address of Entry Point:  0x<hex>
Base of Code:            0x<hex>
Image Base:              0x<16-digit hex>
Section Alignment:       <u32>
File Alignment:          <u32>
Major OS Version:        <u16>
Minor OS Version:        <u16>
Major Image Version:     <u16>
Minor Image Version:     <u16>
Major Subsystem Version: <u16>
Minor Subsystem Version: <u16>
Size of Image:           <u32>
Size of Headers:         <u32>
Subsystem:               <u16>
```


### Project Layout

```
.
├── inc/
│   ├── ctypes.h    # Fixed-width and integer typedefs
│   ├── headers.h   # DOS, PE, and optional header structs
│   └── pehdr.h     # Print function declarations
├── src/
│   ├── main.c      # CLI entry point, file validation, and header parsing
│   └── pehdr.c     # Header output formatting
├── LICENSE
└── Makefile
```

### License

WTFPL — see LICENSE.

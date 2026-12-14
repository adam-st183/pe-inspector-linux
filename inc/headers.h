//
// File: headers.h
// Purpose: Contains all the PE header structures
//

#pragma once

#include "ctypes.h"

struct DosHeader {
    u16 Magic;      // Magic number
    u16 Cblp;       // Bytes on last page of file
    u16 Cp;         // Pages in file
    u16 Crlc;       // Relocations
    u16 Cparhdr;    // Size of header in paragraphs
    u16 Minalloc;   // Minimum extra paragraphs needed
    u16 Maxalloc;   // Maximum extra paragraphs needed
    u16 Ss;         // Initial (relative) SS value
    u16 Sp;         // Initial SP value
    u16 Csum;       // Checksum
    u16 Ip;         // Initial IP value
    u16 Cs;         // Initial (relative) CS value
    u16 Lfarlc;     // File address of relocation table
    u16 Ovno;       // Overlay number
    u16 Res[4];     // Reserved words
    u16 Oemid;      // OEM identifier (for e_oeminfo)
    u16 Oeminfo;    // OEM information; e_oemid specific
    u16 Res2[10];   // Reserved words
    i32 LfaNew;     // File address of new exe header
};

struct PeHeader {
    u32 Signature;          // PE Signature
    u16 Machine;            // Machine type
    u16 NumberOfSections;   // Number of sections
    u32 TimeDateStamp;      // Time and date stamp
    u32 PointerToSymbolTable; // Pointer to symbol table
    u32 NumberOfSymbols;    // Number of symbols
    u16 SizeOfOptionalHeader; // Size of optional header
    u16 Characteristics;    // Characteristics
};

#pragma pack(push, 1)

struct OptionalHeader32 {
    u16 Magic; // 0x10b
    u8  MajorLinkerVersion;
    u8  MinorLinkerVersion;
    u32 SizeOfCode;
    u32 SizeOfInitializedData;
    u32 SizeOfUninitializedData;
    u32 AddressOfEntryPoint;
    u32 BaseOfCode;
    u32 BaseOfData;
    u32 ImageBase;
    u32 SectionAlignment;
    u32 FileAlignment;
    u16 MajorOperatingSystemVersion;
    u16 MinorOperatingSystemVersion;
    u16 MajorImageVersion;
    u16 MinorImageVersion;
    u16 MajorSubsystemVersion;
    u16 MinorSubsystemVersion;
    u32 Win32VersionValue;
    u32 SizeOfImage;
    u32 SizeOfHeaders;
    u32 CheckSum;
    u16 Subsystem;
    u16 DllCharacteristics;
    u32 SizeOfStackReserve;
    u32 SizeOfStackCommit;
    u32 SizeOfHeapReserve;
    u32 SizeOfHeapCommit;
    u32 LoaderFlags;
    u32 NumberOfRvaAndSizes;
};

struct OptionalHeader64 {
    u16 Magic; // 0x20b
    u8  MajorLinkerVersion;
    u8  MinorLinkerVersion;
    u32 SizeOfCode;
    u32 SizeOfInitializedData;
    u32 SizeOfUninitializedData;
    u32 AddressOfEntryPoint;
    u32 BaseOfCode;
    u64 ImageBase;
    u32 SectionAlignment;
    u32 FileAlignment;
    u16 MajorOperatingSystemVersion;
    u16 MinorOperatingSystemVersion;
    u16 MajorImageVersion;
    u16 MinorImageVersion;
    u16 MajorSubsystemVersion;
    u16 MinorSubsystemVersion;
    u32 Win32VersionValue;
    u32 SizeOfImage;
    u32 SizeOfHeaders;
    u32 CheckSum;
    u16 Subsystem;
    u16 DllCharacteristics;
    u64 SizeOfStackReserve;
    u64 SizeOfStackCommit;
    u64 SizeOfHeapReserve;
    u64 SizeOfHeapCommit;
    u32 LoaderFlags;
    u32 NumberOfRvaAndSizes;
};

#pragma pack(pop)


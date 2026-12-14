//
// File: pehdr.c
// Purpose: Prints the info about the file headers
//

#include <stdio.h>
#include "../inc/headers.h"

void PrintPeHeader(struct PeHeader* Pe)
{
    printf("\n========== PE HEADER ==========\n");

    printf("Signature:           0x%08X\n", Pe->Signature);

    switch (Pe->Machine) {
        case 0x014c:
            printf("Machine Arch:        Intel 386\n");
            break;
        case 0x8664:
            printf("Machine Arch:        AMD64\n");
            break;
        default:
            printf("Machine Arch:        Unknown (0x%04X)\n", Pe->Machine);
            break;
    }

    printf("Number of Sections:  %u\n", Pe->NumberOfSections);
    printf("Timestamp:           %u\n", Pe->TimeDateStamp);
    printf("Symbol Table:        0x%08X\n", Pe->PointerToSymbolTable);
    printf("Number of Symbols:   %u\n", Pe->NumberOfSymbols);
    printf("Optional Header Size: %u\n", Pe->SizeOfOptionalHeader);
    printf("Characteristics:     0x%04X\n", Pe->Characteristics);

    printf("===============================\n");
}

void PrintDosHeader(struct DosHeader* Dos)
{
    printf("\n========== DOS HEADER ==========\n");

    printf("Magic:               0x%04X\n", Dos->Magic);
    printf("Bytes on Last Page:  %u\n", Dos->Cblp);
    printf("Pages in File:       %u\n", Dos->Cp);
    printf("Relocations:         %u\n", Dos->Crlc);
    printf("Size of Header:      %u\n", Dos->Cparhdr);
    printf("Min Extra Paragraphs:%u\n", Dos->Minalloc);
    printf("Max Extra Paragraphs:%u\n", Dos->Maxalloc);
    printf("Initial SS Value:    0x%04X\n", Dos->Ss);
    printf("Initial SP Value:    0x%04X\n", Dos->Sp);
    printf("Checksum:            0x%04X\n", Dos->Csum);
    printf("Initial IP Value:    0x%04X\n", Dos->Ip);
    printf("Initial CS Value:    0x%04X\n", Dos->Cs);
    printf("Relocation Table Addr: 0x%04X\n", Dos->Lfarlc);
    printf("Overlay Number:      %u\n", Dos->Ovno);
    printf("OEM Identifier:      %u\n", Dos->Oemid);
    printf("OEM Info:            %u\n", Dos->Oeminfo);
    printf("New EXE Header Addr: 0x%08X\n", Dos->LfaNew);

    printf("===============================\n");
}

void PrintOptionalHeader32(struct OptionalHeader32* Opt)
{
    printf("\n======= OPTIONAL HEADER (PE32) =======\n");

    printf("Magic:                   PE32 Format (0x%04X)\n", Opt->Magic);
    printf("Major Linker Version:    %u\n", Opt->MajorLinkerVersion);
    printf("Minor Linker Version:    %u\n", Opt->MinorLinkerVersion);
    printf("Size of Code:            %u\n", Opt->SizeOfCode);
    printf("Size of Init Data:       %u\n", Opt->SizeOfInitializedData);
    printf("Size of Uninit Data:     %u\n", Opt->SizeOfUninitializedData);
    printf("Address of Entry Point:  0x%08X\n", Opt->AddressOfEntryPoint);
    printf("Base of Code:            0x%08X\n", Opt->BaseOfCode);
    printf("Base of Data:            0x%08X\n", Opt->BaseOfData);
    printf("Image Base:              0x%08X\n", Opt->ImageBase);
    printf("Section Alignment:       %u\n", Opt->SectionAlignment);
    printf("File Alignment:          %u\n", Opt->FileAlignment);
    printf("Major OS Version:        %u\n", Opt->MajorOperatingSystemVersion);
    printf("Minor OS Version:        %u\n", Opt->MinorOperatingSystemVersion);
    printf("Major Image Version:     %u\n", Opt->MajorImageVersion);
    printf("Minor Image Version:     %u\n", Opt->MinorImageVersion);
    printf("Major Subsystem Version: %u\n", Opt->MajorSubsystemVersion);
    printf("Minor Subsystem Version: %u\n", Opt->MinorSubsystemVersion);
    printf("Size of Image:           %u\n", Opt->SizeOfImage);
    printf("Size of Headers:         %u\n", Opt->SizeOfHeaders);
    printf("Subsystem:               %u\n", Opt->Subsystem);

    printf("======================================\n");
}

void PrintOptionalHeader64(struct OptionalHeader64* Opt)
{
    printf("\n====== OPTIONAL HEADER (PE32+) =======\n");

    printf("Magic:                   PE32+ Format (0x%04X)\n", Opt->Magic);
    printf("Major Linker Version:    %u\n", Opt->MajorLinkerVersion);
    printf("Minor Linker Version:    %u\n", Opt->MinorLinkerVersion);
    printf("Size of Code:            %u\n", Opt->SizeOfCode);
    printf("Size of Init Data:       %u\n", Opt->SizeOfInitializedData);
    printf("Size of Uninit Data:     %u\n", Opt->SizeOfUninitializedData);
    printf("Address of Entry Point:  0x%08X\n", Opt->AddressOfEntryPoint);
    printf("Base of Code:            0x%08X\n", Opt->BaseOfCode);
    printf("Image Base:              0x%016llX\n", (ullong)Opt->ImageBase);
    printf("Section Alignment:       %u\n", Opt->SectionAlignment);
    printf("File Alignment:          %u\n", Opt->FileAlignment);
    printf("Major OS Version:        %u\n", Opt->MajorOperatingSystemVersion);
    printf("Minor OS Version:        %u\n", Opt->MinorOperatingSystemVersion);
    printf("Major Image Version:     %u\n", Opt->MajorImageVersion);
    printf("Minor Image Version:     %u\n", Opt->MinorImageVersion);
    printf("Major Subsystem Version: %u\n", Opt->MajorSubsystemVersion);
    printf("Minor Subsystem Version: %u\n", Opt->MinorSubsystemVersion);
    printf("Size of Image:           %u\n", Opt->SizeOfImage);
    printf("Size of Headers:         %u\n", Opt->SizeOfHeaders);
    printf("Subsystem:               %u\n", Opt->Subsystem);
    
    printf("======================================\n");
}
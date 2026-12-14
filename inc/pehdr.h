//
// File: pehdr.h
// Purpose: Defines the functions in pehdr.c so it works in main.c
//

#pragma once

void PrintPeHeader(struct PeHeader* Pe);
void PrintDosHeader(struct DosHeader* Dos);
void PrintOptionalHeader32(struct OptionalHeader32* Opt);
void PrintOptionalHeader64(struct OptionalHeader64* Opt);


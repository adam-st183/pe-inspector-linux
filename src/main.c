//
// File: main.c
// Purpose: Main file for the PE Inspector project
//

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../inc/ctypes.h"
#include "../inc/headers.h"
#include "../inc/pehdr.h"

//
// Just to shorten the names
//

struct DosHeader Dos;
struct PeHeader Pe;
struct OptionalHeader32 Opt32;
struct OptionalHeader64 Opt64;

bool IsValidPeHeader(struct PeHeader* header)
{
    return header->Signature == 0x00004550;
}

bool CheckForValidPeHeader(const char* path, int* OptPe)
{
    //
    // Open the file
    //

    FILE* file = fopen(path, "rb");
    if (!file) {
        printf("Failed to open file: %s\n", path);
        exit(EXIT_FAILURE);
    }

    //
    // Check DOS header
    //

    if (fread(&Dos, sizeof(struct DosHeader), 1, file) != 1) {
        printf("Failed to read DOS header from file: %s\n", path);
        fclose(file);
        return false;
    }

    if (Dos.Magic != 0x5A4D) { // 'MZ' in little-endian
        printf("Invalid DOS header magic number: 0x%X\n", Dos.Magic);
        fclose(file);
        return false;
    }

    if (fseek(file, Dos.LfaNew, SEEK_SET) != 0) {
        printf("Failed to seek to PE header in file: %s\n", path);
        fclose(file);
        return false;
    }

    //
    // Check PE header
    //

    if (fread(&Pe, sizeof(struct PeHeader), 1, file) != 1) {
        printf("Failed to read PE header from file: %s\n", path);
        fclose(file);
        return false;
    }

    if (!IsValidPeHeader(&Pe)) {
        printf("Invalid PE header in file: %s\n", path);
        fclose(file);
        return false;
    }


    //
    // I want to see if it's PE32 or PE32+ and then print the apropriate Opt header
    //

    if (OptPe){
        *OptPe = 0; // Define OptPe
    }

    if (Pe.SizeOfOptionalHeader < sizeof(u16)){ 
        printf("Optional header size too small in file: %s\n", path);
        fclose(file);
        return false;
    }

    long OptOffset = ftell(file);
    if (OptOffset < 0){
        printf("Failed to locate Optional header in file %s\n", path);
        fclose(file);
        return false;
    }

    u16 magic = 0;
    if (fread(&magic, sizeof(u16), 1, file) != 1){
        printf("Failed to read Optional header in file %s\n", path);
        fclose(file);
        return false;
    }

    if (fseek(file, OptOffset, SEEK_SET) != 0){
        printf("Failed to seek Optional header in file: %s\n", path);
        fclose(file);
        return false;
    }

    //
    // Check magic for PE32
    //

    if (magic == 0x10b)
    {
        if (fread(&Opt32, sizeof(struct OptionalHeader32), 1, file) != 1){
            printf("Failed to read PE32 Optional header from file: %s\n", path);
            fclose(file); 
            return false;
        }
    
        if (OptPe){        
            *OptPe = 32; // Sets to 32 because it's PE32 (32-bit)
        }                   
        
    } 
    
    //
    // Check magic for PE32+
    //
    
    else if (magic == 0x20b)
    {
        if (fread(&Opt64, sizeof(struct OptionalHeader64), 1, file) != 1){
            printf("Failed to read PE32+ Optional header from file: %s\n", path);
            fclose(file);
            return false;
        }
        
        if (OptPe){
            *OptPe = 64; // Sets to 64 because it's PE32+ (64-bit)
        }

    }

    bool IsValid = IsValidPeHeader(&Pe);
    fclose(file);
    return IsValid;
}

int main(int argc , char** argv){
    printf("PE Inspector:\n");

    if (argc < 2){
        printf(" Usage:\n peinsp <Path/To/Pe/File>\n");
        return 0;
    }

    int OptPe = 0; // Set OptPe to 0 to just define it
    
    if (!CheckForValidPeHeader(argv[1], &OptPe)){
        printf("Invalid PE header\n");
        return 1;

    } else {

        const char* path = argv[1]; // Define 'path' so we can show the file if something fails

        PrintDosHeader(&Dos);   //
                                // Inside pehdr.c
        PrintPeHeader(&Pe);     //

        //
        // Check the value of OptPe to print the right Opt header info
        //

        if (OptPe == 32){
            PrintOptionalHeader32(&Opt32);  //
        } else if (OptPe == 64){            // Also in pehdr.c
            PrintOptionalHeader64(&Opt64);  //
        } else {
            printf("Failed getting Optional header information in file %s\n", path); 
        }
    }
    return 0;
}

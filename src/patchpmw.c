#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Settings header for pmodew.exe stub
#pragma pack(1)
struct cfg {
    unsigned char pagetables;   // number of page tables under VCPI
    unsigned short selectors;   // max selectors under VCPI/XMS/raw
    unsigned short rmstacklen;  // real mode stack length, in para
    unsigned short pmstacklen;  // protected mode stack length, in para
    unsigned char rmstacks;     // real mode stack nesting
    unsigned char pmstacks;     // protected mode stack nesting
    unsigned char callbacks;    // number of real mode callbacks
    unsigned char mode;         // mode bits
    unsigned char pamapping;    // physical address mappings
    unsigned short crap;
    unsigned char options;      // option flags
    unsigned int extmax;        // maximum extended memory to allocate
    unsigned short lowmin;      // amount of low memory to try and save
} config;

// Default settings
struct cfg setup = {
    8,         // VCPI page tables
    0x100,     // max selectors
    0x40,      // rm stack length
    0x80,      // pm stack length
    8,         // rm stack nesting
    8,         // pm stack nestng
    0x20,      // rm callbacks
    0,         // mode bits (0=prefer DPMI; 1=prefer VCPI)
    4,         // physical address mappings
    0,         // (unused)
    1,         // options (1=show copyright message on startup)
    0x7FFFFFF, // maximum extended memory (64MB)
    0x0000,    // low memory to try and save
};

// Copyright banner
char copyright[] =
    "PMODE/W v1.34 DOS extender - Copyright 1994-2000, Daredevil and Tran";

// Padding for the extra header
char padding[16];

// EXE file header
char header[0x20];

main(int argc, char *argv[])
{
    char *buffer;
    FILE *f,*w;
    unsigned short n, extra_paragraphs, bytes_on_last_page, pages_in_file;
    unsigned int stub_size, old_header_size;

    if (argc != 3) {
        puts("Header patching tool for packed PMODE/W stub.\n");
        puts("Expects an executable packed with aPACK v1.00 by Jibz with zero relocations.\n");
        puts("Usage:  PATCHPMW <input_exe> <output_exe>");
        return 1;
    }

    f = fopen(argv[1], "rb");
    if (!f) {
        printf("Unable to open: %s", argv[1]);
        return 2;
    }

    w = fopen(argv[2], "wb");
    if (!f) {
        printf("Unable to create: %s", argv[2]);
        return 3;
    }

    if (1 != fread(&header[0], sizeof(header), 1, f)) {
        puts("Unable to read EXE header.");
        return 4;
    }

    old_header_size = 16L * *(unsigned short*)&header[0x08]; // header_paragraphs
    if (old_header_size != 32) {
        puts("Unexpected EXE header size.");
        return 4;
    }

    n = *(unsigned short*)&header[0x06]; // relocations_count
    if (n != 0) {
        puts("EXE with relocations not supported.");
        return 4;
    }

    n = *(unsigned short*)&header[0x08]; // header_paragraphs
    if (n != 2) {
        puts("Unsupported EXE header size.");
        return 4;
    }

    extra_paragraphs = (sizeof(copyright) + sizeof(setup) + 15) >> 4;
    //printf("extra_paragraphs: %x\n", extra_paragraphs);
    bytes_on_last_page = *(unsigned short*)&header[0x02];
    //printf("bytes_on_last_page: %x\n", bytes_on_last_page);
    pages_in_file = *(unsigned short*)&header[0x04];
    //printf("pages_in_file: %x\n", pages_in_file);
    stub_size = (512 * (unsigned int)pages_in_file) - 512 + bytes_on_last_page;
    //printf("stub_size: %u\n", stub_size);

    bytes_on_last_page += extra_paragraphs << 4;
    if (bytes_on_last_page > 512) {
        bytes_on_last_page -= 512;
        *(unsigned short*)&header[0x04] = pages_in_file + 1;
    }
    *(unsigned short*)&header[0x02] = bytes_on_last_page;

    *(short*)&header[0x16] += extra_paragraphs; // CS
    *(short*)&header[0x0E] += extra_paragraphs; // SS

    // remove Turbo Link version tag
    header[0x1F] = 0x00;

    memset(padding, 0, sizeof(padding));

    //TODO: We should check results of fwrite, malloc, etc.

    fwrite(&header[0], 0x20, 1, w);
    fwrite(&setup, sizeof(setup), 1, w);
    fwrite(&copyright[0], sizeof(copyright), 1, w);
    fwrite(&padding[0], (extra_paragraphs << 4) - sizeof(setup) - sizeof(copyright), 1, w);

    stub_size -= old_header_size;
    buffer = (char*)malloc(stub_size);
    if (!buffer) {
        puts("Unable to allocate memory.");
        return 5;
    }

    if (1 != fread(buffer, stub_size, 1, f)) {
        puts("Unable to read EXE file.");
        return 5;
    }

    fwrite(buffer, stub_size, 1, w);

    fclose(w);
    fclose(f);
    puts("Done.");
    return 0;
}

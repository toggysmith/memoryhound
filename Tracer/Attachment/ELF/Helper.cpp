#include "Helper.h"

#include "IO/ConsoleLogging.h"

#include <sys/auxv.h>

namespace ELF::Helper {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ElfW(Phdr) const* getDynamicLinkingSegment(ElfW(Phdr) const* programHeaderTable,
                                               const std::uint16_t programHeaderTableSize) {
        ElfW(Phdr) const* currentSegment{ nullptr };

        // Iterate through each segment in the program header table until the segment is found
        // that contains the dynamic-linking information.
        for (std::uint16_t programHeaderIndex{ 0 }; programHeaderIndex < programHeaderTableSize; programHeaderIndex++) {
            currentSegment = reinterpret_cast<ElfW(Phdr)*>(reinterpret_cast<char*>(
                                                           const_cast<ElfW(Phdr)*>(programHeaderTable))
                                                           +
                                                           getauxval(AT_PHENT)
                                                           *
                                                           programHeaderIndex
            );

            if (PT_DYNAMIC == currentSegment->p_type) break;
        }

        if (nullptr == currentSegment) IO::ConsoleLogging::error("Could not find the dynamic linking segment.\n");

        return currentSegment;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    StringTable getStringTable(const ElfW(Addr) sharedObjectBase, ElfW(Phdr) const* dynamicLinkingSegment) {
        StringTable stringTable = {};

        ElfW(Dyn)* currentEntryInDynamicSection{ reinterpret_cast<ElfW(Dyn)*>(sharedObjectBase + dynamicLinkingSegment->p_vaddr) };

        bool hasFoundBase = false, hasFoundSize = false;

        // Iterate through the entries in the dynamic section until we find the one that tells us the base address of
        // the string table (DT_STRTAB) and its size (DT_STRSZ).
        while (currentEntryInDynamicSection->d_tag != DT_NULL && !(hasFoundBase && hasFoundSize)) {
            if (DT_STRTAB == currentEntryInDynamicSection->d_tag) {
                stringTable.base = reinterpret_cast<char*>(currentEntryInDynamicSection->d_un.d_ptr);
                hasFoundBase = true;
            } else if (DT_STRSZ == currentEntryInDynamicSection->d_tag) {
                stringTable.size = currentEntryInDynamicSection->d_un.d_val;
                hasFoundSize = true;
            }

            currentEntryInDynamicSection++;
        }

        return stringTable;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    RelocationTable getRelocationTable(ElfW(Addr) sharedObjectBase, ElfW(Phdr) const* dynamicLinkingSegment) {
        RelocationTable relocationTable = {};

        ElfW(Dyn)* currentEntryInDynamicSection{ reinterpret_cast<ElfW(Dyn)*>(sharedObjectBase + dynamicLinkingSegment->p_vaddr) };

        bool hasFoundBase = false, hasFoundSize = false;

        // Iterate through the entries in the dynamic section until we find the one that tells us the base address of
        // the relocation table (DT_JMPREL) and its size (DT_PLTRELSZ).
        while (currentEntryInDynamicSection->d_tag != DT_NULL && !(hasFoundBase && hasFoundSize)) {
            if (DT_JMPREL == currentEntryInDynamicSection->d_tag) {
                relocationTable.base = reinterpret_cast<ElfW(Rela)*>(currentEntryInDynamicSection->d_un.d_ptr);
                hasFoundBase = true;
            } else if (DT_PLTRELSZ == currentEntryInDynamicSection->d_tag) {
                relocationTable.size = currentEntryInDynamicSection->d_un.d_val;
                hasFoundSize = true;
            }

            currentEntryInDynamicSection++;
        }

        return relocationTable;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    SymbolTable getSymbolTable(ElfW(Addr) sharedObjectBase, ElfW(Phdr) const* dynamicLinkingSegment) {
        SymbolTable symbolTable = {};

        ElfW(Dyn)* currentEntryInDynamicSection{ reinterpret_cast<ElfW(Dyn)*>(sharedObjectBase + dynamicLinkingSegment->p_vaddr) };

        bool hasFoundBase = false, hasFoundEntrySize = false;

        // Iterate through the entries in the dynamic section until we find the one that tells us the base address of
        // the symbol table (DT_SYMTAB) and the size of each entry in it (DT_SYMENT).
        while (currentEntryInDynamicSection->d_tag != DT_NULL && !(hasFoundBase && hasFoundEntrySize)) {
            if (DT_SYMTAB == currentEntryInDynamicSection->d_tag) {
                symbolTable.base = reinterpret_cast<ElfW(Sym)*>(currentEntryInDynamicSection->d_un.d_ptr);
                hasFoundBase = true;
            } else if (DT_SYMENT == currentEntryInDynamicSection->d_tag) {
                symbolTable.entrySize = currentEntryInDynamicSection->d_un.d_val;
                hasFoundEntrySize = true;
            }

            currentEntryInDynamicSection++;
        }

        return symbolTable;
    }
}
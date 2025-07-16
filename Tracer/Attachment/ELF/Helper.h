#ifndef HELPER_H
#define HELPER_H

#include "ELF/StringTable.h"
#include "ELF/RelocationTable.h"
#include "ELF/SymbolTable.h"

#include <link.h>
#include <cstdint>

namespace ELF::Helper {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the segment in a program header table that holds dynamic linking information.
     *
     * @param programHeaderTable The program header table.
     * @param programHeaderTableSize The number of segments in the program header table.
     *
     * @return The segment that holds dynamic linking information.
     */
    ElfW(Phdr) const* getDynamicLinkingSegment(ElfW(Phdr) const* programHeaderTable, std::uint16_t programHeaderTableSize);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the string table for the dynamic section of a shared object.
     *
     * This works by getting the .dynamic section from the PT_DYNAMIC segment in the program header table and then
     * finding the entry in the .dynamic section that corresponds to the string table (.strtab).
     *
     * @param sharedObjectBase The starting address of the shared object in memory.
     * @param dynamicLinkingSegment The address of the segment in the program header table that contains dynamic linking information.
     *
     * @return The string table (.strtab)
     */
    StringTable getStringTable(ElfW(Addr) sharedObjectBase, ElfW(Phdr) const* dynamicLinkingSegment);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the relocation table for the dynamic section of a shared object.
     *
     * This works by getting the .dynamic section from the PT_DYNAMIC segment in the program header table and then
     * finding the entry in the .dynamic section that corresponds to the relocation table (.rel.plt).
     *
     * @param sharedObjectBase The starting address of the shared object in memory.
     * @param dynamicLinkingSegment The address of the segment in the program header table that contains dynamic linking information.
     *
     * @return The relocation table (.rel.plt)
     */
    RelocationTable getRelocationTable(ElfW(Addr) sharedObjectBase, ElfW(Phdr) const* dynamicLinkingSegment);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the symbol table for the dynamic section of a shared object.
     *
     * This works by getting the .dynamic section from the PT_DYNAMIC segment in the program header table and then
     * finding the entry in the .dynamic section that corresponds to the symbol table (.symtab).
     *
     * @param sharedObjectBase The starting address of the shared object in memory.
     * @param dynamicLinkingSegment The address of the segment in the program header table that contains dynamic linking information.
     *
     * @return The symbol table (.symtab)
     */
    SymbolTable getSymbolTable(ElfW(Addr) sharedObjectBase, ElfW(Phdr) const* dynamicLinkingSegment);
}

#endif // HELPER_H
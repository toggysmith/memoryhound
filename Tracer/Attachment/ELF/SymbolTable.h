#ifndef SYMBOLTABLE_H
#define SYMBOLTABLE_H

#include <link.h>

namespace ELF {
    /**
     * Represents a symbol table in memory defined by its starting address and the size of each entry.
     *
     * SEE: https://wiki.osdev.org/ELF_Tutorial#The_Symbol_Table
     */
    struct SymbolTable {
        ElfW(Sym)* base;
        ElfW(Xword) entrySize;
    };
}

#endif // SYMBOLTABLE_H
#ifndef SHAREDOBJECT_H
#define SHAREDOBJECT_H

#include "RelocationTable.h"
#include "SymbolTable.h"
#include "StringTable.h"

#include <link.h>

namespace ELF {
    /**
     * Represent a shared object, defined by its starting address and three tables in its dynamic section: relocation,
     * symbol, and string.
     */
    struct SharedObject {
        ElfW(Addr) base;
        RelocationTable relocationTable;
        SymbolTable symbolTable;
        StringTable stringTable;
    };
}

#endif // SHAREDOBJECT_H
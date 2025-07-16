#ifndef STRINGTABLE_H
#define STRINGTABLE_H

#include <link.h>

namespace ELF {
    /**
     * Represents a string table in memory defined by its starting address and size.
     *
     * SEE: https://wiki.osdev.org/ELF_Tutorial#The_String_Table
     */
    struct StringTable {
        char* base;
        ElfW(Xword) size;
    };
}

#endif // STRINGTABLE_H
#ifndef RELOCATIONTABLE_H
#define RELOCATIONTABLE_H

#include <link.h>

namespace ELF {
    /**
     * Represents a relocation table in memory defined by its starting address and size.
     *
     * SEE: https://wiki.osdev.org/ELF_Tutorial#Relocation_Sections
     */
    struct RelocationTable {
        ElfW(Rela)* base;
        ElfW(Xword) size;
    };
}

#endif // RELOCATIONTABLE_H
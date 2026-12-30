#pragma once

#include <elf.h>
#include <stddef.h>

#define ELF_CLASS ELFCLASS64
#define ELF_MACHINE EM_IA64

using elf_ehdr = Elf64_Ehdr;
using elf_phdr = Elf64_Phdr;
using elf_dyn = Elf64_Dyn;
using elf_rel = Elf64_Rel;
using elf_rela = Elf64_Rela;
using elf_relr = Elf64_Relr;
using elf_sym = Elf64_Sym;
using elf_addr = Elf64_Addr;

using elf_info = Elf64_Xword;
using elf_addend = Elf64_Sxword;

using elf_version = Elf64_Half;
using elf_verdef = Elf64_Verdef;
using elf_verdaux = Elf64_Verdaux;
using elf_verneed = Elf64_Verneed;
using elf_vernaux = Elf64_Vernaux;

#define ELF_R_SYM ELF64_R_SYM
#define ELF_R_TYPE ELF64_R_TYPE
#define ELF_ST_BIND ELF64_ST_BIND
#define ELF_ST_TYPE ELF64_ST_TYPE

#define R_NONE R_IA64_NONE
#define R_JUMP_SLOT R_IA64_IPLTLSB
#define R_ABSOLUTE R_IA64_DIR64LSB
#define R_GLOB_DAT R_IA64_DIR64LSB
#define R_FPTR R_IA64_FPTR64LSB
#define R_RELATIVE R_IA64_REL64LSB
#define R_IRELATIVE 0xffffff
// #define R_OFFSET
#define R_COPY R_IA64_COPY
#define R_TLS_DTPMOD R_IA64_DTPMOD64LSB
#define R_TLS_DTPREL R_IA64_DTPREL64LSB
#define R_TLS_TPREL R_IA64_TPREL64LSB
// #define R_TLS_TPREL_NEG
// #define R_TLSDESC

constexpr inline bool tlsAboveTp = false;
constexpr inline uintptr_t tlsOffsetFromTp = 0;

using ifunc_handler = elf_addr (*)(void);

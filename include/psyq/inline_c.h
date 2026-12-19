#ifndef PSYQ_INLINE_C_H
#define PSYQ_INLINE_C_H

/* GTE access macros, after the SDK's inline_c.h. The coprocessor mnemonics
   are the assembler macros of include/gte_macros.inc. */

#define gte_ldv0(r0) __asm__ volatile( \
    "lwc2 $0, 0(%0)\n\tlwc2 $1, 4(%0)" : : "r"(r0))

#define gte_ldv3c(r0) __asm__ volatile( \
    "lwc2 $0, 0(%0)\n\tlwc2 $1, 4(%0)\n\tlwc2 $2, 8(%0)\n\t" \
    "lwc2 $3, 12(%0)\n\tlwc2 $4, 16(%0)\n\tlwc2 $5, 20(%0)" : : "r"(r0))

#define gte_ldv3(r0, r1, r2) __asm__ volatile( \
    "lwc2 $0, 0(%0)\n\tlwc2 $1, 4(%0)\n\tlwc2 $2, 0(%1)\n\t" \
    "lwc2 $3, 4(%1)\n\tlwc2 $4, 0(%2)\n\tlwc2 $5, 4(%2)" \
    : : "r"(r0), "r"(r1), "r"(r2))

#define gte_ldsxy3(r0, r1, r2) __asm__ volatile( \
    "mtc2 %0, $12\n\tmtc2 %2, $14\n\tmtc2 %1, $13" \
    : : "r"(r0), "r"(r1), "r"(r2))

#define gte_rtps() __asm__ volatile("nop\n\tnop\n\trtps")
#define gte_rtpt() __asm__ volatile("nop\n\tnop\n\trtpt")
#define gte_rtv0() __asm__ volatile("nop\n\tnop\n\tmvmva 1, 0, 0, 3, 0")
#define gte_rtv0tr() __asm__ volatile("nop\n\tnop\n\tmvmva 1, 0, 0, 0, 0")

#define gte_nclip() __asm__ volatile("nop\n\tnop\n\tnclip")

#define gte_ldrgb(r0) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(r0))

#define gte_ncs() __asm__ volatile("nop\n\tnop\n\tncs")

#define gte_nct() __asm__ volatile("nop\n\tnop\n\tnct")

#define gte_strgb(r0) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(r0) : "memory")

#define gte_strgb3(r0, r1, r2) __asm__ volatile( \
    "swc2 $20, 0(%0)\n\tswc2 $21, 0(%1)\n\tswc2 $22, 0(%2)" \
    : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsxy(r0) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz(r0) __asm__ volatile("swc2 $19, 0(%0)" : : "r"(r0) : "memory")

#define gte_stopz(r0) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile( \
    "swc2 $12, 0(%0)\n\tswc2 $13, 0(%1)\n\tswc2 $14, 0(%2)" \
    : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsxy3c(r0) __asm__ volatile( \
    "swc2 $12, 0(%0)\n\tswc2 $13, 4(%0)\n\tswc2 $14, 8(%0)" : : "r"(r0) : "memory")

#define gte_stsz3c(r0) __asm__ volatile( \
    "swc2 $17, 0(%0)\n\tswc2 $18, 4(%0)\n\tswc2 $19, 8(%0)" : : "r"(r0) : "memory")

#define gte_stlvnl(r0) __asm__ volatile( \
    "swc2 $25, 0(%0)\n\tswc2 $26, 4(%0)\n\tswc2 $27, 8(%0)" : : "r"(r0) : "memory")

#define gte_SetRotMatrix(r0) __asm__ volatile( \
    "lw $12, 0(%0)\n\tlw $13, 4(%0)\n\tctc2 $12, $0\n\t" \
    "ctc2 $13, $1\n\tlw $12, 8(%0)\n\tlw $13, 12(%0)\n\t" \
    "lw $14, 16(%0)\n\tctc2 $12, $2\n\tctc2 $13, $3\n\t" \
    "ctc2 $14, $4" \
    : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile( \
    "lw $12, 20(%0)\n\tlw $13, 24(%0)\n\tctc2 $12, $5\n\t" \
    "lw $14, 28(%0)\n\tctc2 $13, $6\n\tctc2 $14, $7" \
    : : "r"(r0) : "$12", "$13", "$14")

#define gte_lddp(r0) __asm__ volatile("mtc2 %0, $8" : : "r"(r0))

#define gte_ldlvl(r0) __asm__ volatile( \
    "lwc2 $9, 0(%0)\n\tlwc2 $10, 4(%0)\n\tlwc2 $11, 8(%0)" : : "r"(r0))

#define gte_ldfcdir(r0, r1, r2) __asm__ volatile( \
    "ctc2 %0, $21\n\tctc2 %1, $22\n\tctc2 %2, $23" \
    : : "r"(r0), "r"(r1), "r"(r2))

#define gte_intpl() __asm__ volatile("nop\n\tnop\n\tintpl")
#define gte_dpcs() __asm__ volatile("nop\n\tnop\n\tdpcs")
#define gte_dpcs_b() __asm__ volatile("dpcs")

#define gte_ReadRotMatrix(r0) __asm__ volatile( \
    "cfc2 $12, $0\n\tcfc2 $13, $1\n\tsw $12, 0(%0)\n\t" \
    "sw $13, 4(%0)\n\tcfc2 $12, $2\n\tcfc2 $13, $3\n\t" \
    "cfc2 $14, $4\n\tsw $12, 8(%0)\n\tsw $13, 12(%0)\n\t" \
    "sw $14, 16(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")

/* Not SDK names: one register each, from a value, where the game's code
   loads the far colour's components or the colour one statement at a time. */
#define gte_ldrfc(r0) __asm__ volatile("ctc2 %0, $21" : : "r"(r0))
#define gte_ldgfc(r0) __asm__ volatile("ctc2 %0, $22" : : "r"(r0))
#define gte_ldbfc(r0) __asm__ volatile("ctc2 %0, $23" : : "r"(r0))
/* Any data or control register to or from a value. */
#define gte_mtc2(r0, n) __asm__ volatile("mtc2 %0, $" #n : : "r"(r0))
#define gte_ctc2(r0, n) __asm__ volatile("ctc2 %0, $" #n : : "r"(r0))
#define gte_mfc2(r0, n) __asm__ volatile("mfc2 %0, $" #n : "=r"(r0))
#define gte_cfc2(r0, n) __asm__ volatile("cfc2 %0, $" #n : "=r"(r0))
#define gte_cfc2_n(r0, n) __asm__ volatile("cfc2 %0, $" #n "\n\tnop" : "=r"(r0))
#define gte_swc2o(r0, n, o) __asm__ volatile("swc2 $" #n ", " #o "(%0)" : : "r"(r0) : "memory")
#define gte_lwc2o(r0, n, o) __asm__ volatile("lwc2 $" #n ", " #o "(%0)" : : "r"(r0))
#define gte_nclip_b() __asm__ volatile("nclip")
#define gte_rtps_1() __asm__ volatile("nop\n\trtps")
#define gte_rtps_b() __asm__ volatile("rtps")
#define gte_rtv0_1() __asm__ volatile("nop\n\tmvmva 1, 0, 0, 3, 0")
#define gte_mfc2_n(r0, n) __asm__ volatile("mfc2 %0, $" #n "\n\tnop" : "=r"(r0))
#define gte_sqr0_b() __asm__ volatile("sqr 0")
#define gte_ctc2z(n) __asm__ volatile("ctc2 $0, $" #n)
#define gte_mtc2z(n) __asm__ volatile("mtc2 $0, $" #n)
#define gte_ldfc0() __asm__ volatile("ctc2 $0, $21\n\tctc2 $0, $22\n\tctc2 $0, $23")
#define gte_ldrgbdir(r0) __asm__ volatile("mtc2 %0, $6" : : "r"(r0))
/* The far colour from three words, as func_8009211C has it: through v0, v1
   and the pointer's own register, which it overwrites. */
#define gte_ldfc_v(r0) __asm__ volatile( \
    "lw $2, 4(%0)\n\tlw $3, 8(%0)\n\tlw %0, 0(%0)\n\tnop\n\t" \
    "ctc2 %0, $21\n\tctc2 $2, $22\n\tctc2 $3, $23" \
    : : "r"(r0) : "$2", "$3")
#define gte_strgbo(r0, o) __asm__ volatile("swc2 $22, " #o "(%0)" : : "r"(r0) : "memory")

/* More of the same, from the second half of game_80090210. */
#define gte_stsv(r0) __asm__ volatile( \
    "mfc2 $12, $9\n\tmfc2 $13, $10\n\tmfc2 $14, $11\n\t" \
    "sh $12, 0(%0)\n\tsh $13, 2(%0)\n\tsh $14, 4(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_rtv0_b() __asm__ volatile("mvmva 1, 0, 0, 3, 0")
#define gte_rtv1_b() __asm__ volatile("mvmva 1, 0, 1, 3, 0")
#define gte_rtv2_b() __asm__ volatile("mvmva 1, 0, 2, 3, 0")
#define gte_mtc2_n(r0, n) __asm__ volatile("mtc2 %0, $" #n "\n\tnop" : : "r"(r0))
#define gte_nop() __asm__ volatile("nop")

#define gte_nccs() __asm__ volatile("nop\n\tnop\n\tnccs")

#define gte_sqr0_1() __asm__ volatile("nop\n\tsqr 0")

#define gte_ldir123(r0) __asm__ volatile( \
    "mtc2 %0, $9\n\tmtc2 %0, $10\n\tmtc2 %0, $11" : : "r"(r0))
#define gte_gpl12() __asm__ volatile("nop\n\tnop\n\tgpl 1")

#define gte_dpct_b() __asm__ volatile("dpct")

/* SDK names: the depth cue, the flag word and a quarter of the last z, stored. */
#define gte_stdp(r0) __asm__ volatile("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg(r0) __asm__ volatile( \
    "cfc2 $12, $31\n\tnop\n\tsw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stszotz(r0) __asm__ volatile( \
    "mfc2 $12, $19\n\tnop\n\tsra $12, $12, 2\n\tsw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_ldtr(r0, r1, r2) __asm__ volatile( \
    "ctc2 %0, $5\n\tctc2 %1, $6\n\tctc2 %2, $7" \
    : : "r"(r0), "r"(r1), "r"(r2))
#define gte_gpf12_b() __asm__ volatile("gpf 1")

#define gte_sqr0() __asm__ volatile("nop\n\tnop\n\tsqr 0")
#define gte_rtpt_b() __asm__ volatile("rtpt")
#define gte_gpl12_b() __asm__ volatile("gpl 1")
#define gte_rtv0tr_b() __asm__ volatile("mvmva 1, 0, 0, 0, 0")
#define gte_gpf12() __asm__ volatile("nop\n\tnop\n\tgpf 1")

/* The far colour's three components from one value (after gte_ldir123). */
#define gte_ldfc123(r0) __asm__ volatile( \
    "ctc2 %0, $21\n\tctc2 %0, $22\n\tctc2 %0, $23" : : "r"(r0))

/* The translation's half of the library's gte_ReadRotMatrix. */
#define gte_ReadRotMatrix_tr(r0) __asm__ volatile( \
    "cfc2 $12, $5\n\tcfc2 $13, $6\n\tcfc2 $14, $7\n\t" \
    "sw $12, 20(%0)\n\tsw $13, 24(%0)\n\tsw $14, 28(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")

#endif

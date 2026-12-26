#ifndef DISION_SPU_TRANSFER_H
#define DISION_SPU_TRANSFER_H

/* Mode 2 takes the SPU byte address. Mode 3 takes a 32-bit RAM address
 * followed by the byte count. Modes 0 and 1 take no extra words. */
int _spu_t(int mode, ...);

/* CDK saves the o32 argument registers in consecutive stack slots. The
 * first operand follows the mode word. Other compilers use native varargs. */
#if __GNUC__ == 2 && !defined(__clang__)
typedef unsigned int *SpuArgs;
#define SPU_START(ap, last) ((ap) = (unsigned int *)((unsigned long)&(last) + sizeof(int)))
#define SPU_ARG(ap) ((ap) += 1, (ap)[-1])
#define SPU_END(ap) ((void)0)
#else
typedef __builtin_va_list SpuArgs;
#define SPU_START(ap, last) __builtin_va_start(ap, last)
#define SPU_ARG(ap) __builtin_va_arg(ap, unsigned int)
#define SPU_END(ap) __builtin_va_end(ap)
#endif

#endif

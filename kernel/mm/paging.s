.code32
.section .text
.intel_syntax noprefix

.globl load_c3
.type load_c3, @function
load_c3:
  mov eax, [esp+4]
  mov cr3, eax
  mov eax, cr0
  or eax, 0x80000000
  mov cr0, eax

  ret

.size load_c3, . - load_c3

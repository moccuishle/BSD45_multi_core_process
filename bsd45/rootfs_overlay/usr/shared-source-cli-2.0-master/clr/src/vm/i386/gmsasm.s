.text
_LazyMachStateCaptureState:
.globl _LazyMachStateCaptureState
    mov 4(%esp), %ecx
    movl $0, 36(%ecx)
    mov %edi,4(%ecx)
    mov %esi,12(%ecx)
    mov %ebx,20(%ecx)
    mov %ebp,40(%ecx)
    lea 4(%esp), %eax
    mov %eax, 44(%ecx)
    mov (%esp), %eax
    mov %eax, 48(%ecx)
    xor %eax, %eax
    ret

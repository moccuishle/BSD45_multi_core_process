.text
_SWITCH_helper: .globl _SWITCH_helper
        pop %eax
        pop %ecx
        pop %edx
        push %eax
        cmp %ecx, %edx
        jbe LRangeOK
        mov %ecx, %edx
LRangeOK:
        lea 0x2(%edx,%edx,4), %edx
        add %edx, %eax
        ret

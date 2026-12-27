.text
_JIT_WriteBarrierStart:
.globl _JIT_WriteBarrierStart
    ret
.align 4
_JIT_CheckedWriteBarrier:
.globl _JIT_CheckedWriteBarrier
    movl 4(%esp), %ecx
    movl 8(%esp), %edx
    mov %edx, %eax
    mov %ecx, %edx
    jmp _JIT_CheckedWriteBarrierEAX
.align 4
_JIT_WriteBarrier:
.globl _JIT_WriteBarrier
    movl 4(%esp), %ecx
    movl 8(%esp), %edx
    mov %edx, %eax
    mov %ecx, %edx
    jmp _JIT_WriteBarrierEAX
.align 4
_JIT_CheckedWriteBarrierEAX:
.globl _JIT_CheckedWriteBarrierEAX
    cmp _g_lowest_address, %edx
    jb LJIT_WriteBarrierOutOfRangeEAX
    cmp _g_highest_address, %edx
    jae LJIT_WriteBarrierOutOfRangeEAX
.globl _JIT_WriteBarrierEAX
_JIT_WriteBarrierEAX:
    cmp _g_ephemeral_low, %EAX
    jb LJIT_WriteBarrierOutOfRangeEAX
    cmp _g_ephemeral_high, %EAX
    jae LJIT_WriteBarrierOutOfRangeEAX
    mov %EAX, (%edx)
    shr $10, %edx
    add _g_card_table, %edx
    cmpb $0xFF, (%edx)
    jne LJIT_WriteBarrierSetEAX
    ret
LJIT_WriteBarrierSetEAX:
    movb $0xFF, (%edx)
    ret
LJIT_WriteBarrierOutOfRangeEAX:
    mov %EAX, (%edx)
    ret
.align 4
_JIT_CheckedWriteBarrierEBX:
.globl _JIT_CheckedWriteBarrierEBX
    cmp _g_lowest_address, %edx
    jb LJIT_WriteBarrierOutOfRangeEBX
    cmp _g_highest_address, %edx
    jae LJIT_WriteBarrierOutOfRangeEBX
.globl _JIT_WriteBarrierEBX
_JIT_WriteBarrierEBX:
    cmp _g_ephemeral_low, %EBX
    jb LJIT_WriteBarrierOutOfRangeEBX
    cmp _g_ephemeral_high, %EBX
    jae LJIT_WriteBarrierOutOfRangeEBX
    mov %EBX, (%edx)
    shr $10, %edx
    add _g_card_table, %edx
    cmpb $0xFF, (%edx)
    jne LJIT_WriteBarrierSetEBX
    ret
LJIT_WriteBarrierSetEBX:
    movb $0xFF, (%edx)
    ret
LJIT_WriteBarrierOutOfRangeEBX:
    mov %EBX, (%edx)
    ret
.align 4
_JIT_CheckedWriteBarrierECX:
.globl _JIT_CheckedWriteBarrierECX
    cmp _g_lowest_address, %edx
    jb LJIT_WriteBarrierOutOfRangeECX
    cmp _g_highest_address, %edx
    jae LJIT_WriteBarrierOutOfRangeECX
.globl _JIT_WriteBarrierECX
_JIT_WriteBarrierECX:
    cmp _g_ephemeral_low, %ECX
    jb LJIT_WriteBarrierOutOfRangeECX
    cmp _g_ephemeral_high, %ECX
    jae LJIT_WriteBarrierOutOfRangeECX
    mov %ECX, (%edx)
    shr $10, %edx
    add _g_card_table, %edx
    cmpb $0xFF, (%edx)
    jne LJIT_WriteBarrierSetECX
    ret
LJIT_WriteBarrierSetECX:
    movb $0xFF, (%edx)
    ret
LJIT_WriteBarrierOutOfRangeECX:
    mov %ECX, (%edx)
    ret
.align 4
_JIT_CheckedWriteBarrierESI:
.globl _JIT_CheckedWriteBarrierESI
    cmp _g_lowest_address, %edx
    jb LJIT_WriteBarrierOutOfRangeESI
    cmp _g_highest_address, %edx
    jae LJIT_WriteBarrierOutOfRangeESI
.globl _JIT_WriteBarrierESI
_JIT_WriteBarrierESI:
    cmp _g_ephemeral_low, %ESI
    jb LJIT_WriteBarrierOutOfRangeESI
    cmp _g_ephemeral_high, %ESI
    jae LJIT_WriteBarrierOutOfRangeESI
    mov %ESI, (%edx)
    shr $10, %edx
    add _g_card_table, %edx
    cmpb $0xFF, (%edx)
    jne LJIT_WriteBarrierSetESI
    ret
LJIT_WriteBarrierSetESI:
    movb $0xFF, (%edx)
    ret
LJIT_WriteBarrierOutOfRangeESI:
    mov %ESI, (%edx)
    ret
.align 4
_JIT_CheckedWriteBarrierEDI:
.globl _JIT_CheckedWriteBarrierEDI
    cmp _g_lowest_address, %edx
    jb LJIT_WriteBarrierOutOfRangeEDI
    cmp _g_highest_address, %edx
    jae LJIT_WriteBarrierOutOfRangeEDI
.globl _JIT_WriteBarrierEDI
_JIT_WriteBarrierEDI:
    cmp _g_ephemeral_low, %EDI
    jb LJIT_WriteBarrierOutOfRangeEDI
    cmp _g_ephemeral_high, %EDI
    jae LJIT_WriteBarrierOutOfRangeEDI
    mov %EDI, (%edx)
    shr $10, %edx
    add _g_card_table, %edx
    cmpb $0xFF, (%edx)
    jne LJIT_WriteBarrierSetEDI
    ret
LJIT_WriteBarrierSetEDI:
    movb $0xFF, (%edx)
    ret
LJIT_WriteBarrierOutOfRangeEDI:
    mov %EDI, (%edx)
    ret
.align 4
_JIT_CheckedWriteBarrierEBP:
.globl _JIT_CheckedWriteBarrierEBP
    cmp _g_lowest_address, %edx
    jb LJIT_WriteBarrierOutOfRangeEBP
    cmp _g_highest_address, %edx
    jae LJIT_WriteBarrierOutOfRangeEBP
.globl _JIT_WriteBarrierEBP
_JIT_WriteBarrierEBP:
    cmp _g_ephemeral_low, %EBP
    jb LJIT_WriteBarrierOutOfRangeEBP
    cmp _g_ephemeral_high, %EBP
    jae LJIT_WriteBarrierOutOfRangeEBP
    mov %EBP, (%edx)
    shr $10, %edx
    add _g_card_table, %edx
    cmpb $0xFF, (%edx)
    jne LJIT_WriteBarrierSetEBP
    ret
LJIT_WriteBarrierSetEBP:
    movb $0xFF, (%edx)
    ret
LJIT_WriteBarrierOutOfRangeEBP:
    mov %EBP, (%edx)
    ret
.align 4
_JIT_ByRefWriteBarrier:
.globl _JIT_ByRefWriteBarrier
    mov (%esi), %ecx
    cmp _g_lowest_address, %edi
    jb LJIT_ByRefWriteBarrierOutOfRange
    cmp _g_highest_address, %edi
    jae LJIT_ByRefWriteBarrierOutOfRange
    cmp _g_ephemeral_low, %ecx
    jb LJIT_ByRefWriteBarrierOutOfRange
    cmp _g_ephemeral_high, %ecx
    jae LJIT_ByRefWriteBarrierOutOfRange
    mov %ecx, (%edi)
    mov %edi, %ecx
    add $4, %esi
    add $4, %edi
    shr $10, %ecx
    add _g_card_table, %ecx
    cmpb $0xFF, (%ecx)
    jne LJIT_ByRefWriteBarrierSet
    ret
LJIT_ByRefWriteBarrierSet:
    movb $0xFF, (%ecx)
    ret
LJIT_ByRefWriteBarrierOutOfRange:
    mov %ecx, (%edi)
    add $4,%esi
    add $4,%edi
    ret
_JIT_WriteBarrierLast:
.globl _JIT_WriteBarrierLast
    ret
_JIT_LLsh:
.globl _JIT_LLsh
    cmp $32, %ecx
    jae LLshMORE32
    shld %cl,%eax,%edx
    shl %cl,%eax
    ret
LLshMORE32:
    mov %eax,%edx
    xor %eax,%eax
    shl %cl,%edx
    ret
_JIT_LRsh:
.globl _JIT_LRsh
    cmp $32, %ecx
    jae LRshMORE32
    shrd %cl,%edx,%eax
    sar %cl,%edx
    ret
LRshMORE32:
    mov %edx,%eax
    sar $31,%edx
    sar %cl,%eax
    ret
_JIT_LRsz:
.globl _JIT_LRsz
    cmp $32, %ecx
    jae LRszMORE32
    shrd %cl,%edx,%eax
    shr %cl,%edx
    ret
LRszMORE32:
    mov %edx,%eax
    xor %edx,%edx
    shr %cl,%eax
    ret
_JIT_WriteBarrierReg_PreGrow:
.globl _JIT_WriteBarrierReg_PreGrow
    mov %ecx, (%edx)
    cmp $0xF0F0F0F0, %ecx
    jb LNoWriteBarrierPre
    shr $10, %edx
    cmpb $0xFF, 0xF0F0F0F0(%edx)
    jne LWriteBarrierPre
LNoWriteBarrierPre:
    ret
LWriteBarrierPre:
    movb $0xFF, 0xF0F0F0F0(%edx)
    ret
_JIT_WriteBarrierReg_PostGrow:
.globl _JIT_WriteBarrierReg_PostGrow
    mov %ecx, (%edx)
    cmp $0xF0F0F0F0, %ecx
    jb LNoWriteBarrierPost
    cmp $0xF0F0F0F0, %ecx
    jae LNoWriteBarrierPost
    shr $10, %edx
    cmpb $0xFF, 0xF0F0F0F0(%edx)
    jne LWriteBarrierPost
LNoWriteBarrierPost:
    ret
LWriteBarrierPost:
    movb $0xFF, 0xF0F0F0F0(%edx)
    ret
_JIT_TailCall:
.globl _JIT_TailCall
    call *_GetThread
    push %eax
    push %ecx
    push %edx
    testb $0xFF, _g_TailCanSkipTripForGC
    jz TripForGC
    testl $0x5F, 0x04(%eax)
    jz NoTripForGC
TripForGC:
    push $0xDDDDDDDD
    push $0xCCCCCCCC
    push %ebp
    push %esp
    push %ebx
    push %esp
    push %esi
    push %esp
    push %edi
    push %esp
    push %esp
    call _JIT_TailCallHelper
    pop %edx
    pop %edi
    pop %ecx
    pop %esi
    pop %edx
    pop %ebx
    pop %ecx
    pop %ebp
    pop %edx
    pop %ecx
NoTripForGC:
    mov 12 +8(%esp), %edx
    mov 12 +16(%esp), %eax
    mov 12 +12(%esp), %ecx
    test $1, %edx
    jz NoCalleeSaveRegisters
    mov -4(%ebp), %edi
    mov -8(%ebp), %esi
    mov -12(%ebp), %ebx
NoCalleeSaveRegisters:
    push 4(%ebp)
    push %edi
    push %esi
    lea 8(%ebp,%eax,4), %edi
    lea 24 +20(%esp,%ecx,4), %esi
    mov (%ebp), %ebp
    test $2, %edx
    jnz VSDTailCall
    test %ecx, %ecx
    jz ArgumentsCopied
ArgumentCopyLoop:
    mov -4(%esi), %eax
    sub $4, %edi
    sub $4, %esi
    mov %eax, (%edi)
    dec %ecx
    jnz ArgumentCopyLoop
ArgumentsCopied:
    mov 4+4(%esp), %eax
    mov 24 +4(%esp), %ecx
    mov %eax, -4(%edi)
    mov %ecx, -8(%edi)
    lea -8(%edi), %eax
    pop %esi
    pop %edi
    pop %ecx
    pop %edx
    pop %ecx
    mov %eax, %esp
    ret
VSDTailCall:
    cmpl $_JIT_TailCallReturnFromVSD, 8(%esp)
    jz VSDTailCallFrameInserted_DoSlideUpArgs
    sub $(4 + 32), %edi
    cmp %esi, %edi
    jae VSDSpaceForFrameChecked
    mov %esi, %eax
    sub %edi, %eax
    sub %eax, %esp
    mov %ecx, %eax
    mov %ecx, %edx
    neg %eax
    add $11, %edx
    lea -(24 +20)(%esi,%eax,4), %esi
    lea -(24 +20)(%edi,%eax,4), %edi
VSDAllocFrameCopyLoop:
    mov (%esi), %eax
    mov %eax, (%edi)
    add $4, %esi
    add $4, %edi
    dec %edx
    jnz VSDAllocFrameCopyLoop
    mov %edi, %esi
VSDSpaceForFrameChecked:
    mov _s_gsCookie, %eax
    mov %eax, (%edi)
    mov _g_TailCallFrameVptr, %eax
    mov 8(%esp), %edx
    mov %eax, 4(%edi)
    mov %edx, 4 +28(%edi)
    mov 4(%esp), %eax
    mov 0(%esp), %edx
    mov %eax, 4 +12(%edi)
    mov %edx, 4 +16(%edi)
    mov %ebx, 4 +20(%edi)
    mov %ebp, 4 +24(%edi)
    mov 20(%esp), %ebx
    mov 0x0C(%ebx), %eax
    lea 4(%edi), %edx
    mov %eax, 4 +4(%edi)
    mov %edx, 0x0C(%ebx)
    lea 4 +24(%edi), %ebp
    cmp %edi, %esi
    jne VSDTailCallFrameInserted_DoSlideUpArgs
    mov 24 +0(%esp), %edx
    mov %edx, 4 +8(%edi)
    neg %ecx
    lea (%edi,%ecx,4), %edi
    jmp VSDArgumentsCopied
VSDTailCallFrameInserted_DoSlideUpArgs:
    mov 24 +0(%esp), %edx
    mov %edx, 4 +8(%edi)
    test %ecx, %ecx
    jz VSDArgumentsCopied
VSDArgumentCopyLoop:
    mov -4(%esi), %eax
    sub $4, %edi
    sub $4, %esi
    mov %eax, (%edi)
    dec %ecx
    jnz VSDArgumentCopyLoop
VSDArgumentsCopied:
    mov 24 +4(%esp), %ecx
    movl $_JIT_TailCallReturnFromVSD, -4(%edi)
    mov %ecx, -12(%edi)
    mov (%ecx), %ecx
    mov %ecx, -8(%edi)
    add $12, %esp
    pop %edx
    pop %ecx
    lea -12(%edi), %esp
    pop %eax
    ret
    nop
    nop
    nop
    call *(%eax)
.globl _JIT_TailCallReturnFromVSD
_JIT_TailCallReturnFromVSD:
    call VSDHelperLabel
VSDHelperLabel:
    mov 8 +4(%esp), %esi
    mov %esi, 0x0C(%ebx)
    add $20, %esp
    pop %edi
    pop %esi
    pop %ebx
    pop %ebp
    ret
_JIT_MonStart:
.globl _JIT_MonStart
    ret
_JIT_MonEnterWorker:
.globl _JIT_MonEnterWorker
    movl 4(%esp), %ecx
    jmp LMonEnterWorkerBody
LMonEnterWorkerBody:
    pushl %ebx
    movl $50, %ebx
    pushl %esi
    testl %ecx, %ecx
    jz MonEnterFramedLockHelper
    call *_GetThread
    movl 12(%esp), %ecx
    movl %eax, %esi
    movl 0x04(%esi), %eax
    andl $0x00000001, %eax
    jz MonEnterRetryThinLock
    jmp MonEnterFramedLockHelper
MonEnterRetryThinLock:
    movl -4(%ecx), %eax
    test $0x1800ffff, %eax
    jnz MonEnterNeedMoreTests
    movl 0x1c(%esi), %edx
    cmpl $0x000003FF, %edx
    ja MonEnterFramedLockHelper
    orl %eax, %edx
    nop
    cmpxchgl %edx, -4(%ecx)
    jnz MonEnterPrepareToWaitThinLock
    addl $1, 0x18(%esi)
    popl %esi
    popl %ebx
    ret
MonEnterNeedMoreTests:
    testl $0x08000000, %eax
    jnz MonEnterHaveHashOrSyncBlockIndex
    testl $0x10000000, %eax
    jnz MonEnterPrepareToWaitThinLock
    movl %eax, %edx
    andl $0x000003FF, %edx
    cmpl 0x1c(%esi), %edx
    jne MonEnterPrepareToWaitThinLock
    leal 0x00000400(%eax), %edx
    testl $0x0000FC00, %edx
    jz MonEnterFramedLockHelper
    nop
    cmpxchgl %edx, -4(%ecx)
    jnz MonEnterRetryHelperThinLock
    popl %esi
    popl %ebx
    ret
MonEnterPrepareToWaitThinLock:
    cmpl $1, 20 +_g_SystemInfo
    jle MonEnterFramedLockHelper
    movl %ebx, %eax
MonEnterdelayLoopThinLock:
    rep
    nop
    decl %eax
    jnz MonEnterdelayLoopThinLock
    imul $3, %ebx, %ebx
    imul $20000, 20 +_g_SystemInfo, %eax
    cmpl %eax, %ebx
    jle MonEnterRetryHelperThinLock
    jmp MonEnterFramedLockHelper
MonEnterRetryHelperThinLock:
    jmp MonEnterRetryThinLock
MonEnterHaveHashOrSyncBlockIndex:
    testl $0x04000000, %eax
    jnz MonEnterFramedLockHelper
    andl $0x03ffffff, %eax
    movl _g_pSyncTable, %edx
    movl 0(%edx, %eax, 8), %edx
    testl %edx, %edx
    jz MonEnterFramedLockHelper
    leal 0(%edx), %edx
MonEnterRetrySyncBlock:
    movl 0(%edx), %eax
    testl %eax, %eax
    jne MonEnterHaveWaiters
    movl $1, %ecx
    nop
    cmpxchgl %ecx, 0(%edx)
    jnz MonEnterRetryHelperSyncBlock
    movl %esi, 8 (%edx)
    incl 0x18(%esi)
    incl 4(%edx)
    popl %esi
    popl %ebx
    ret
MonEnterHaveWaiters:
    cmpl %esi, 8(%edx)
    jne MonEnterPrepareToWait
    incl 4(%edx)
    popl %esi
    popl %ebx
    ret
MonEnterPrepareToWait:
    cmpl $1, 20 +_g_SystemInfo
    jle MonEnterHaveWaiters1
    movl %ebx, %eax
MonEnterdelayLoop:
    rep
    nop
    decl %eax
    jnz MonEnterdelayLoop
    imul $3, %ebx, %ebx
    imul $20000, 20 +_g_SystemInfo, %eax
    cmpl %eax, %ebx
    jle MonEnterRetrySyncBlock
MonEnterHaveWaiters1:
    popl %esi
    popl %ebx
    movl %edx, %ecx
    jmp _JITutil_MonContention
MonEnterRetryHelperSyncBlock:
    jmp MonEnterRetrySyncBlock
MonEnterFramedLockHelper:
    popl %esi
    popl %ebx
    jmp _JIT_MonEnterWorker_Portable
_JIT_MonTryEnter:
.globl _JIT_MonTryEnter
    pushl %edx
    pushl %ebx
    movl $50, %ebx
    pushl %esi
    test %ecx, %ecx
    jz MonTryEnterFramedLockHelper
    cmpl $-1, %edx
    jl MonTryEnterFramedLockHelper
    call *_GetThread
    movl 16(%esp), %ecx
    movl %eax, %esi
    movl 0x04(%esi), %eax
    andl $0x00000001, %eax
    jz MonTryEnterRetryThinLock
    jmp MonTryEnterFramedLockHelper
MonTryEnterRetryThinLock:
    movl -4(%ecx), %eax
    test $0x1800ffff, %eax
    jnz MonTryEnterNeedMoreTests
    movl 0x1c(%esi), %edx
    cmpl $0x000003FF, %edx
    ja MonTryEnterFramedLockHelper
    orl %eax, %edx
    nop
    cmpxchgl %edx, -4(%ecx)
    jnz MonTryEnterRetryHelperThinLock
    addl $1, 0x18(%esi)
    popl %esi
    popl %ebx
    addl $4, %esp
    movl $1, %eax
    ret
MonTryEnterNeedMoreTests:
    testl $0x08000000, %eax
    jnz MonTryEnterHaveSyncBlockIndexOrHash
    testl $0x10000000, %eax
    jnz MonTryEnterRetryHelperThinLock
    movl %eax, %edx
    andl $0x000003FF, %edx
    cmpl 0x1c(%esi), %edx
    jne MonTryEnterPrepareToWaitThinLock
    leal 0x00000400(%eax), %edx
    testl $0x0000FC00, %edx
    jz MonTryEnterFramedLockHelper
    nop
    cmpxchgl %edx, -4(%ecx)
    jnz MonTryEnterRetryHelperThinLock
    popl %esi
    popl %ebx
    addl $4, %esp
    movl $1, %eax
    ret
MonTryEnterPrepareToWaitThinLock:
    cmpl $1, 20 +_g_SystemInfo
    jle MonTryEnterFramedLockHelper
    movl %ebx, %eax
MonTryEnterdelayLoopThinLock:
    rep
    nop
    decl %eax
    jnz MonTryEnterdelayLoopThinLock
    imul $3, %ebx, %ebx
    imul $20000, 20 +_g_SystemInfo, %eax
    cmpl %eax, %ebx
    jle MonTryEnterRetryHelperThinLock
    jmp MonTryEnterWouldBlock
MonTryEnterRetryHelperThinLock:
    jmp MonTryEnterRetryThinLock
MonTryEnterHaveSyncBlockIndexOrHash:
    testl $0x04000000, %eax
    jnz MonTryEnterFramedLockHelper
    andl $0x03ffffff, %eax
    movl _g_pSyncTable, %edx
    movl 0(%edx, %eax, 8), %edx
    testl %edx, %edx
    jz MonTryEnterFramedLockHelper
    leal 0(%edx), %edx
MonTryEnterRetrySyncBlock:
    movl 0(%edx), %eax
    testl %eax, %eax
    jne MonTryEnterHaveWaiters
    pushl %ebx
    movl $1, %ebx
    nop
    cmpxchgl %ebx, 0(%edx)
    popl %ebx
    jnz MonTryEnterRetryHelperSyncBlock
    mov %esi, 8 (%edx)
    incl 4(%edx)
    incl 0x18(%esi)
    popl %esi
    popl %ebx
    addl $4, %esp
    movl $1, %eax
    ret
MonTryEnterHaveWaiters:
    cmpl %esi, 8(%edx)
    jne MonTryEnterPrepareToWait
    incl 4(%edx)
    popl %esi
    popl %ebx
    addl $4, %esp
    movl $1, %eax
    ret
MonTryEnterPrepareToWait:
    cmpl $1, 20 +_g_SystemInfo
    jle MonTryEnterWouldBlock
    movl %ebx, %eax
MonTryEnterdelayLoop:
    rep
    nop
    decl %eax
    jnz MonTryEnterdelayLoop
    imul $3, %ebx, %ebx
    imul $20000, 20 +_g_SystemInfo, %eax
    cmpl %eax, %ebx
    jle MonTryEnterRetrySyncBlock
MonTryEnterWouldBlock:
    popl %esi
    popl %ebx
    popl %edx
    test %edx, %edx
    jnz MonTryEnterBlock
    xorl %eax, %eax
    ret
MonTryEnterRetryHelperSyncBlock:
    jmp MonTryEnterRetrySyncBlock
MonTryEnterFramedLockHelper:
    popl %esi
    popl %ebx
    popl %edx
MonTryEnterBlock:
    jmp _JIT_MonTryEnter_Portable
_JIT_MonExitWorker:
.globl _JIT_MonExitWorker
    movl 4(%esp), %ecx
    jmp LMonExitWorkerBody
LMonExitWorkerBody:
    pushl %esi
    testl %ecx, %ecx
    jz MonExitFramedLockHelper
    call *_GetThread
    movl 8(%esp), %ecx
    movl %eax, %esi
MonExitRetryThinLock:
    movl -4(%ecx), %eax
    test $0x18000000, %eax
    jnz MonExitNeedMoreTests
    movl %eax, %edx
    andl $0x000003FF, %edx
    cmpl 0x1c(%esi), %edx
    jne MonExitFramedLockHelper
    testl $0x0000FC00, %eax
    jne MonExitDecRecursionLevel
    xorl %eax, %edx
    nop
    cmpxchgl %edx, -4(%ecx)
    jnz MonExitRetryHelperThinLock
    subl $1, 0x18(%esi)
    popl %esi
    ret
MonExitDecRecursionLevel:
    leal -0x00000400(%eax), %edx
    nop
    cmpxchgl %edx, -4(%ecx)
    jnz MonExitRetryHelperThinLock
    popl %esi
    ret
MonExitNeedMoreTests:
    testl $0x14000000, %eax
    jnz MonExitFramedLockHelper
    movl _g_pSyncTable, %edx
    andl $0x03ffffff, %eax
    movl 0(%edx, %eax, 8), %edx
    test %edx, %edx
    jz MonExitFramedLockHelper
    lea 0(%edx), %edx
    cmpl %esi, 8(%edx)
    jne MonExitFramedLockHelper
    decl 4(%edx)
    jz MonExitLastRecursion
    popl %esi
    ret
MonExitRetryHelperThinLock:
    jmp MonExitRetryThinLock
MonExitFramedLockHelper:
    popl %esi
    jmp _JIT_MonExitWorker_Portable
MonExitLastRecursion:
    decl 0x18(%esi)
    movl $0, 8(%edx)
MonExitRetry:
    movl 0(%edx), %eax
    lea -1(%eax), %esi
    nop
    cmpxchg %esi, 0(%ecx)
    jne MonExitRetryHelper
    popl %esi
    testl $0xFFFFFFFE, %eax
    jne MonExitMustSignal
    ret
MonExitMustSignal:
    mov %edx, %ecx
    jmp _JITutil_MonSignal
MonExitRetryHelper:
    jmp MonExitRetry
_JIT_MonEnterStatic:
.globl _JIT_MonEnterStatic
    movl 4(%esp), %ecx
    jmp LMonEnterStaticBody
LMonEnterStaticBody:
    pushl %ebx
MonEnterStaticRetry:
    movl 0(%ecx), %eax
    testl %eax, %eax
    jne MonEnterStaticHaveWaiters
    movl $1, %ebx
    nop
    cmpxchgl %ebx, 0(%ecx)
    jnz MonEnterStaticRetryHelper
    popl %ebx
    call *_GetThread
    movl 4(%esp), %ecx
    mov %eax, 8(%ecx)
    incl 4(%ecx)
    incl 0x18(%eax)
    ret
MonEnterStaticHaveWaiters:
    pushl %eax
    call *_GetThread
    movl %eax, %ebx
    popl %eax
    movl 8(%esp), %ecx
    cmpl %ebx, 8(%ecx)
    jne MonEnterStaticPrepareToWait
    incl 4(%ecx)
    popl %ebx
    ret
MonEnterStaticPrepareToWait:
    popl %ebx
    jmp _JITutil_MonContention
MonEnterStaticRetryHelper:
    jmp MonEnterStaticRetry
_JIT_MonExitStatic:
.globl _JIT_MonExitStatic
    movl 4(%esp), %ecx
    jmp LMonExitStaticBody
LMonExitStaticBody:
    call *_GetThread
    movl 4(%esp), %ecx
    cmpl %eax, 8(%ecx)
    jne MonExitStaticLockError
    decl 4(%ecx)
    jz MonExitStaticLastRecursion
    ret
MonExitStaticLastRecursion:
    decl 0x18(%eax)
    movl $0, 8(%ecx)
    pushl %ebx
MonExitStaticRetry:
    movl 0(%ecx), %eax
    leal -1(%eax), %ebx
    nop
    cmpxchgl %ebx, 0(%ecx)
    jne MonExitStaticRetryHelper
    popl %ebx
    testl $0xFFFFFFFE, %eax
    jne MonExitStaticMustSignal
    ret
MonExitStaticMustSignal:
    jmp _JITutil_MonSignal
MonExitStaticRetryHelper:
    jmp MonExitStaticRetry
MonExitStaticLockError:
    movl $5, %ecx
    jmp _JIT_InternalThrow
_JIT_MonLast:
.globl _JIT_MonLast
    ret

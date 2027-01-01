.text
_ResetCurrentContext:
.globl _ResetCurrentContext
    push %ebp
    mov %esp, %ebp
    sub $4, %esp
    cld
    fnstcw 0xfffffffc(%ebp)
    fninit
    andw $0x0f00, 0xfffffffc(%ebp)
    orw $0x007f, 0xfffffffc(%ebp)
    fldcw 0xfffffffc(%ebp)
    leave
    ret
_NakedThrowHelper:
.globl _NakedThrowHelper
    mov %esp, %edx
    push %ebp
    push %ebx
    push %esi
    push %edi
    push %edx
    push %ecx
    sub $12,%esp
    mov %esp, %ecx
    push _s_gsCookie
    push %ecx
    call _LinkFrameAndThrow
    pop %eax
    pop %ebp
    ret $4
_ResumeAtJitEHHelper:
.globl _ResumeAtJitEHHelper
    mov 4(%esp),%edx
    push 0x18(%edx)
    push 0x1c(%edx)
    call ___edg_eh_stack_trim
    add $8,%esp
    mov 4(%esp),%edx
    mov 0x00(%edx), %eax
    mov 0x04(%edx), %ebx
    mov 0x10(%edx), %esi
    mov 0x14(%edx), %edi
    mov 0x18(%edx), %ebp
    mov 0x1c(%edx), %esp
    jmp *0x20(%edx)
_CallJitEHFilterHelper:
.globl _CallJitEHFilterHelper
    push %ebp
    mov %esp, %ebp
    push %ebx
    push %esi
    push %edi
    mov 8(%ebp), %eax
    test %eax, %eax
    jz DONE_SHADOWSP_FILTER
    mov %esp, %ebx
    sub $4, %ebx
    or $0x1, %ebx
    mov %ebx, (%eax)
DONE_SHADOWSP_FILTER:
    mov 12(%ebp), %edx
    mov 0x00(%edx), %eax
    mov 0x04(%edx), %ebx
    mov 0x10(%edx), %esi
    mov 0x14(%edx), %edi
    mov 0x18(%edx), %ebp
    call *0x20(%edx)
    pop %edi
    pop %esi
    pop %ebx
    pop %ebp
    ret $8
_CallJitEHFinallyHelper:
.globl _CallJitEHFinallyHelper
    push %ebp
    mov %esp, %ebp
    push %ebx
    push %esi
    push %edi
    mov 8(%ebp), %eax
    test %eax, %eax
    jz DONE_SHADOWSP_FINALLY
    mov %esp, %ebx
    sub $4, %ebx
    mov %ebx, (%eax)
DONE_SHADOWSP_FINALLY:
    mov 12(%ebp), %edx
    mov 0x00(%edx), %eax
    mov 0x04(%edx), %ebx
    mov 0x10(%edx), %esi
    mov 0x14(%edx), %edi
    mov 0x18(%edx), %ebp
    call *0x20(%edx)
    pop %edi
    pop %esi
    pop %ebx
    pop %ebp
    ret $8
_GetSpecificCpuTypeAsm:
.globl _GetSpecificCpuTypeAsm
    push %ebx
    pushf
    pop %ecx
    mov %ecx, %eax
    xor $0x200000, %ecx
    push %ecx
    popf
    pushf
    pop %ecx
    xor %eax, %ecx
    push %eax
    popf
    test $0x200000, %ecx
    jz Assume486
    xor %eax, %eax
    cpuid
    test %eax, %eax
    jz Assume486
    mov $1, %eax
    cpuid
    and $0x0ff0, %eax
    jmp CpuTypeDone
Assume486:
    mov $0x0400, %eax
CpuTypeDone:
    pop %ebx
    ret
_GetSpecificCpuFeaturesAsm:
.globl _GetSpecificCpuFeaturesAsm
    push %ebx
    pushf
    pop %ecx
    mov %ecx, %eax
    xor $0x200000, %ecx
    push %ecx
    popf
    pushf
    pop %ecx
    xor %eax, %ecx
    push %eax
    popf
    test $0x200000, %ecx
    jz CpuFeaturesFail
    xor %eax, %eax
    cpuid
    test %eax, %eax
    jz CpuFeaturesDone
    mov $1, %eax
    cpuid
    mov %edx, %eax
    mov 8(%esp), %edx
    test %edx, %edx
    jz CpuFeaturesDone
    mov %ebx, (%edx)
    jmp CpuFeaturesDone
CpuFeaturesFail:
    xor %eax, %eax
CpuFeaturesDone:
    pop %ebx
    ret $4
_OrMaskUP:
.globl _OrMaskUP
    mov 4(%esp), %ecx
    mov 8(%esp), %edx
    or %edx, (%ecx)
    ret
_AndMaskUP:
.globl _AndMaskUP
    mov 4(%esp), %ecx
    mov 8(%esp), %edx
    and %edx, (%ecx)
    ret
_ExchangeUP:
.globl _ExchangeUP
    mov 4(%esp), %ecx
    mov 8(%esp), %edx
    mov (%ecx), %eax
LRetryExchange:
    cmpxchg %edx, (%ecx)
    jne LRetryExchange1
    ret
LRetryExchange1:
    jmp LRetryExchange
_ExchangeAddUP:
.globl _ExchangeAddUP
    mov 4(%esp), %ecx
    mov 8(%esp), %eax
    xadd %eax, (%ecx)
    ret
_CompareExchangeUP:
.globl _CompareExchangeUP
    mov 4(%esp), %ecx
    mov 8(%esp), %edx
    mov 12(%esp), %eax
    cmpxchg %edx, (%ecx)
    ret
_IncrementUP:
.globl _IncrementUP
    mov 4(%esp), %ecx
    mov $1, %eax
    xadd %eax, (%ecx)
    inc %eax
    ret
_DecrementUP:
.globl _DecrementUP
    mov 4(%esp), %ecx
    mov $-1, %eax
    xadd %eax, (%ecx)
    dec %eax
    ret
_OrMaskMP:
.globl _OrMaskMP
    mov 4(%esp), %ecx
    mov 8(%esp), %edx
    lock
    or %edx, (%ecx)
    ret
_AndMaskMP:
.globl _AndMaskMP
    mov 4(%esp), %ecx
    mov 8(%esp), %edx
    lock
    and %edx, (%ecx)
    ret
_ExchangeMP:
.globl _ExchangeMP
    mov 4(%esp), %ecx
    mov 8(%esp), %edx
    mov (%ecx), %eax
LRetryExchangeMP:
    lock
    cmpxchg %edx, (%ecx)
    jne LRetryExchangeMP1
    ret
LRetryExchangeMP1:
    jmp LRetryExchangeMP
_ExchangeLongMP8b:
.globl _ExchangeLongMP8b
    mov 4(%esp), %ecx
    push %esi
    push %ebx
    mov %ecx, %esi
    mov 16(%esp), %ebx
    mov 20(%esp), %ecx
LelMP8bPre:
    mov (%esi), %eax
    mov 4(%esi), %edx
    lock
    cmpxchg8b (%esi)
    jnz LelMP8bPre
    pop %ebx
    pop %esi
    ret
_CompareExchangeMP:
.globl _CompareExchangeMP
    mov 4(%esp), %ecx
    mov 8(%esp), %edx
    mov 12(%esp), %eax
    lock
    cmpxchg %edx, (%ecx)
    ret
_CompareExchangeLongMP8b:
.globl _CompareExchangeLongMP8b
    mov 4(%esp), %ecx
    push %ebx
    push %esi
    mov %ecx, %esi
    mov 24(%esp), %edx
    mov 28(%esp), %eax
    mov 16(%esp), %ebx
    mov 20(%esp), %ecx
    lock
    cmpxchg8b (%esi)
    pop %esi
    pop %ebx
    ret
_ExchangeAddMP:
.globl _ExchangeAddMP
    mov 4(%esp), %ecx
    mov 8(%esp), %eax
    lock
    xadd %eax, (%ecx)
    ret
_ExchangeAddLongMP8b:
.globl _ExchangeAddLongMP8b
    mov 4(%esp), %ecx
    push %esi
    push %ebx
    mov %ecx, %esi
LealMP8bPre:
    mov (%esi), %eax
    mov 4(%esi), %edx
    mov 16(%esp), %ebx
    mov 20(%esp), %ecx
    add (%esi), %ebx
    adc 4(%esi), %ecx
    lock
    cmpxchg8b (%esi)
    jnz LealMP8bPre
    pop %ebx
    pop %esi
    ret
_IncrementMP:
.globl _IncrementMP
    mov 4(%esp), %ecx
    mov $1, %eax
    lock
    xadd %eax, (%ecx)
    inc %eax
    ret
_IncrementLongMP8b:
.globl _IncrementLongMP8b
    push %esi
    push %ebx
    mov 12(%esp), %esi
    xor %edx, %edx
    xor %eax, %eax
    xor %ecx, %ecx
    mov $1, %ebx
    lock
    cmpxchg8b (%esi)
    jz LDoneInc8b
LPreemptedInc8b:
    mov %edx, %ecx
    mov %eax, %ebx
    add $1, %ebx
    adc $0, %ecx
    lock
    cmpxchg8b (%esi)
    jnz LPreemptedInc8b
LDoneInc8b:
    mov %ecx, %edx
    mov %ebx, %eax
    pop %ebx
    pop %esi
    ret
_DecrementMP:
.globl _DecrementMP
    mov 4(%esp), %ecx
    mov $-1, %eax
    lock
    xadd %eax, (%ecx)
    dec %eax
    ret
_DecrementLongMP8b:
.globl _DecrementLongMP8b
    push %esi
    push %ebx
    mov 12(%esp), %esi
    xor %ebx, %ebx
    xor %eax, %eax
    mov $-1, %ecx
    mov %ecx, %ebx
    lock
    cmpxchg8b (%esi)
    jz LDoneDec8b
LPreemptedDec8b:
    mov %edx, %ecx
    mov %eax, %ebx
    sub $1, %ebx
    sbb $0, %ecx
    lock
    cmpxchg8b (%esi)
    jnz LPreemptedDec8b
LDoneDec8b:
    mov %ecx, %edx
    mov %ebx, %eax
    pop %ebx
    pop %esi
    ret
_StubRareEnable:
.globl _StubRareEnable
    push %eax
    push %edx
    push %ebx
    call _StubRareEnableWorker
    add     $4, %esp
    pop %edx
    pop %eax
    ret
_StubRareDisableHR:
.globl _StubRareDisableHR
    push %edx
    push %esi
    push %ebx
    call _StubRareDisableHRWorker
    add     $8, %esp
    pop %edx
    ret
_StubRareDisableTHROW:
.globl _StubRareDisableTHROW
    push %eax
    push %edx
    push %esi
    push %ebx
    call _StubRareDisableTHROWWorker
    add     $8, %esp
    pop %edx
    pop %eax
    ret
_StubRareDisableRETURN:
.globl _StubRareDisableRETURN
    push %eax
    push %edx
    push %esi
    push %ebx
    call _StubRareDisableRETURNWorker
    add     $8, %esp
    pop %edx
    pop %eax
    ret
_InternalExceptionWorker:
.globl _InternalExceptionWorker
    pop %edx
    add %eax, %esp
    push %edx
    jmp _JIT_InternalThrow
_ArrayOpStubNullException:
.globl _ArrayOpStubNullException
    pop %esi
    pop %edi
    mov $0, %ecx
    jmp _InternalExceptionWorker
_ArrayOpStubRangeException:
.globl _ArrayOpStubRangeException
    pop %esi
    pop %edi
    mov $3, %ecx
    jmp _InternalExceptionWorker
_ArrayOpStubTypeMismatchException:
.globl _ArrayOpStubTypeMismatchException
    pop %esi
    pop %edi
    mov $6, %ecx
    jmp _InternalExceptionWorker
_CallDescrWorker:
.globl _CallDescrWorker
    push %ebp
    mov %esp, %ebp
    mov 8(%ebp), %eax
    mov 12(%ebp), %ecx
    test %ecx, %ecx
    jz donestack
    sub $4, %eax
    push (%eax)
    dec %ecx
    jz donestack
    sub $4, %eax
    push (%eax)
    dec %ecx
    jz donestack
stackloop:
    sub $4, %eax
    push (%eax)
    dec %ecx
    jnz stackloop
donestack:
    mov 16(%ebp), %eax
    mov (%eax), %edx
    mov 4(%eax), %ecx
    call *24(%ebp)
    mov 20(%ebp), %ecx
    cmp $4, %ecx
    je ReturnsFloat
    cmp $8, %ecx
    je ReturnsDouble
    leave
    ret
ReturnsFloat:
    fstps 20(%ebp)
    mov 20(%ebp), %eax
    leave
    ret
ReturnsDouble:
    fstpl 20(%ebp)
    mov 20(%ebp), %eax
    mov 24(%ebp), %edx
    leave
    ret
_HelperMethodFrameRestoreState:
.globl _HelperMethodFrameRestoreState
    mov 4(%esp), %eax
    cmp $0, 36(%eax)
    jz doRet
    lea 12(%eax), %edx
    cmp %edx, 8(%eax)
    jnz SkipESI
    mov (%edx), %esi
SkipESI:
    lea 4(%eax), %edx
    cmp %edx, 0(%eax)
    jnz SkipEDI
    mov (%edx), %edi
SkipEDI:
    lea 20(%eax), %edx
    cmp %edx, 16(%eax)
    jnz SkipEBX
    mov (%edx), %ebx
SkipEBX:
    lea 28(%eax), %edx
    cmp %edx, 24(%eax)
    jnz SkipEBP
    mov (%edx), %ebp
SkipEBP:
doRet:
    xor %eax, %eax
    ret
_GetThreadGeneric:
.globl _GetThreadGeneric
    push %ebp
    mov %esp, %ebp
    push %ecx
    push %edx
    push _gThreadTLSIndex
    call _TlsGetValue
    add     $4, %esp
    pop %edx
    pop %ecx
    leave
    ret
_GetAppDomainGeneric:
.globl _GetAppDomainGeneric
    push %ebp
    mov %esp, %ebp
    push %ecx
    push %edx
    push _gAppDomainTLSIndex
    call _TlsGetValue
    add     $4, %esp
    pop %edx
    pop %ecx
    leave
    ret
_JIT_EndCatch:
.globl _JIT_EndCatch
    push %ebx
    push %esi
    mov 8(%esp), %esi
    push $0
    push $0
    push $0
    call _COMPlusEndCatch
    add $12, %esp
    mov %eax, %ebx
    push %ebp
    push %ebx
    push %esi
    call _COMPlusCheckForAbort
    add $12, %esp
    test %eax, %eax
    jnz AbortEndCatch
    mov %ebx, %edx
    mov %esi, %eax
    pop %esi
    pop %ebx
    mov %edx, %esp
    jmp *%eax
AbortEndCatch:
    mov %ebx, %edx
    mov %eax, %ecx
    pop %esi
    pop %ebx
    mov %edx, %esp
    jmp *%ecx
_NDirectGenericStubWorker:
.globl _NDirectGenericStubWorker
    push %ebp
    mov %esp, %ebp
    sub $24, %esp
    lea -4(%ebp), %eax
    push %eax
    push 12(%ebp)
    push 8(%ebp)
    call _NDirectGenericStubComputeFrameSize
    add $12, %esp
    add $3, %eax
    and $-4, %eax
    sub %eax, %esp
    push %esp
    lea -8(%ebp), %eax
    push %eax
    lea -12(%ebp), %eax
    push %eax
    lea -16(%ebp), %eax
    push %eax
    push -4(%ebp)
    push 12(%ebp)
    push 8(%ebp)
    call _NDirectGenericStubBuildArguments
    add $28, %esp
    test $0x0100, %eax
    jz doit
    test $0x0200, %eax
    jz regularthiscall
    pop %eax
    pop %ecx
    push %eax
    jmp doit
regularthiscall:
    pop %ecx
doit:
    mov %esp, -20(%ebp)
    call *-8(%ebp)
.globl _NDirectGenericStubReturnFromCall
_NDirectGenericStubReturnFromCall:
    mov %esp, -24(%ebp)
    push -24(%ebp)
    push -20(%ebp)
    push %edx
    push %eax
    push -12(%ebp)
    push -16(%ebp)
    push -4(%ebp)
    push 12(%ebp)
    push 8(%ebp)
    call _NDirectGenericStubPostCall
    add $36, %esp
    leave
    ret $8
_DllImportForDelegateGenericStubWorker:
.globl _DllImportForDelegateGenericStubWorker
.globl _DllImportForDelegateGenericStubReturnFromCall
_DllImportForDelegateGenericStubReturnFromCall:
    int $3
_CTPMethodTable__CallTargetHelper2:
.globl _CTPMethodTable__CallTargetHelper2
    push %ebp
    mov %esp, %ebp
    mov 12(%ebp), %ecx
    mov 16(%ebp), %edx
    call *8(%ebp)
    mov %ebp, %esp
    pop %ebp
    ret $0xc
_CTPMethodTable__CallTargetHelper3:
.globl _CTPMethodTable__CallTargetHelper3
    push %ebp
    mov %esp, %ebp
    push 20(%ebp)
    mov 12(%ebp), %ecx
    mov 16(%ebp), %edx
    call *8(%ebp)
    mov %ebp, %esp
    pop %ebp
    ret $0x10
_setFPReturn:
.globl _setFPReturn
    mov 4(%esp), %eax
    cmp $4, %eax
    jz setFPReturn4
    cmp $8, %eax
    jnz setFPReturnNot8
    fldl 8(%esp)
setFPReturnNot8:
    ret $12
setFPReturn4:
    flds 8(%esp)
    ret $12
_getFPReturn:
.globl _getFPReturn
    mov 4(%esp), %ecx
    mov 8(%esp), %eax
    cmp $4, %ecx
    jz getFPReturn4
    cmp $8, %ecx
    jnz getFPReturnNot8
    fstpl (%eax)
getFPReturnNot8:
    ret $8
getFPReturn4:
    fstps (%eax)
    ret $8
_UM2MThunk_WrapperHelper:
.globl _UM2MThunk_WrapperHelper
    push %ebp
    mov %esp, %ebp
    mov 12(%ebp), %ecx
    test %ecx, %ecx
    jz UM2MThunk_ArgsComplete
    mov 8(%ebp), %eax
UM2MThunk_CopyArg:
    push -4(%eax,%ecx)
    sub $4, %ecx
    jnz UM2MThunk_CopyArg
UM2MThunk_ArgsComplete:
    mov 20(%ebp), %eax
    mov 24(%ebp), %ecx
    call *16(%ebp)
    mov %ebp, %esp
    pop %ebp
    ret $20
_UMThunkStubRareDisable:
.globl _UMThunkStubRareDisable
    push %eax
    push %ecx
    push %esi
    push %eax
    push %ecx
    call _UMThunkStubRareDisableWorker
    add     $12, %esp
    pop %ecx
    pop %eax
    ret
_CRemotingServices__CheckForContextMatch:
.globl _CRemotingServices__CheckForContextMatch
    push %ebx
    mov 4(%eax), %ebx
    call *_GetThread
    mov 0x3c(%eax), %eax
    sub %ebx, %eax
    pop %ebx
    ret
_CRemotingServices__DispatchInterfaceCall:
.globl _CRemotingServices__DispatchInterfaceCall
    mov 0x8(%ecx), %eax
    call *0x14(%ecx)
    test %eax, %eax
    jnz CtxMismatch
    push %ebx
    mov 8(%esp), %eax
    movzbl 4(%eax),%ebx
    neg %ebx
    mov -16(%eax,%ebx,8), %eax
    mov 0(%eax), %eax
    mov 0(%eax), %ebx
    mov 0xc(%ecx), %eax
    mov 0(%eax), %eax
    mov 0(%eax), %eax
    mov (%eax,%ebx,4), %eax
    mov 8(%esp), %ebx
    movw 0(%ebx), %bx
    and $0xffff, %ebx
    mov (%eax,%ebx,4), %eax
    pop %ebx
    add $0x8, %esp
    jmp *%eax
CtxMismatch:
    add $0x4, %esp
    jmp *_g_dwOOContextAddr
_CRemotingServices__CallFieldGetter:
.globl _CRemotingServices__CallFieldGetter
    push %ebp
    mov %esp, %ebp
    push 20(%ebp)
    push 24(%ebp)
    mov 12(%ebp), %ecx
    mov 16(%ebp), %edx
    lea retAddrFieldGetter, %eax
    push %eax
    push 8(%ebp)
    jmp *_g_dwTPStubAddr
retAddrFieldGetter:
    mov %ebp, %esp
    pop %ebp
    ret $0x14
_CRemotingServices__CallFieldSetter:
.globl _CRemotingServices__CallFieldSetter
    push %ebp
    mov %esp, %ebp
    push 20(%ebp)
    push 24(%ebp)
    mov 12(%ebp), %ecx
    mov 16(%ebp), %edx
    lea retAddrFieldSetter, %eax
    push %eax
    push 8(%ebp)
    jmp *_g_dwTPStubAddr
retAddrFieldSetter:
    mov %ebp, %esp
    pop %ebp
    ret $0x14
_CTPMethodTable__GenericCheckForContextMatch:
.globl _CTPMethodTable__GenericCheckForContextMatch
    push %ebp
    mov %esp, %ebp
    push %ecx
    mov 8(%ebp), %ecx
    mov 0x8(%ecx), %eax
    call *0x14(%ecx)
    test %eax, %eax
    mov $0, %eax
    setz %al
    pop %ecx
    mov %ebp, %esp
    pop %ebp
    ret $0x4
_JIT_ProfilerEnterLeaveStub:
.globl _JIT_ProfilerEnterLeaveStub
    ret $16
_JIT_ProfilerTailcallStub:
.globl _JIT_ProfilerTailcallStub
    ret $12
_GetCurrentIP:
.globl _GetCurrentIP
    mov (%esp), %eax
    ret
_GetCurrentSP:
.globl _GetCurrentSP
    mov %esp, %eax
    ret
_ProfileEnterNaked:
.globl _ProfileEnterNaked
    push %esi
    push %edi
    push 8(%esp)
    push %esp
    push %eax
    mov %esp, %eax
    add $44, %eax
    mov %eax, 4(%esp)
    pop %eax
    push %ecx
    push %edx
    push %eax
    push $0
    push $0
    push $0
    push $0
    mov 48(%esp), %ecx
    push %ecx
    push %esp
    mov 60(%esp), %edx
    call _ProfileEnter
    add $20, %esp
    pop %eax
    pop %edx
    pop %ecx
    add $8, %esp
    pop %edi
    pop %esi
    ret $16
_ProfileLeaveNaked:
.globl _ProfileLeaveNaked
    push %ecx
    push %edx
    push 8(%esp)
    push %esp
    push %eax
    mov %esp, %eax
    add $32, %eax
    mov %eax, 4(%esp)
    pop %eax
    push %ecx
    push %edx
    push %eax
    fstsw %ax
    and $0x3800, %ax
    cmp $0, %ax
    jnz SaveFPReg
    push $0
    push $0
    push $0
    push $0
    jmp Continue
SaveFPReg:
    push $1
    sub $4, %esp
    fsts (%esp)
    sub $8, %esp
    fstpl (%esp)
Continue:
    mov 48(%esp), %ecx
    push %ecx
    push %esp
    mov 60(%esp), %edx
    call _ProfileLeave
    cmp $0, 16(%esp)
    jz NoRestore
    fldl 4(%esp)
NoRestore:
    add $20, %esp
    pop %eax
    add $16, %esp
    pop %edx
    pop %ecx
    ret $16
_ProfileTailcallNaked:
.globl _ProfileTailcallNaked
    push %ecx
    push %edx
    push 8(%esp)
    push %esp
    push %eax
    mov %esp, %eax
    add $32, %eax
    mov %eax, 4(%esp)
    pop %eax
    push %ecx
    push %edx
    push %eax
    push $0
    push $0
    push $0
    push $0
    mov 48(%esp), %ecx
    push %ecx
    push %esp
    mov 60(%esp), %edx
    call _ProfileTailcall
    add $20, %esp
    add $20, %esp
    pop %edx
    pop %ecx
    ret $12
_ResolveWorkerAsmStub:
.globl _ResolveWorkerAsmStub
    push %ecx
    push %edx
    lea 16(%esp), %edx
    push %edx
    lea 24(%esp), %edx
    push %edx
    push %ebp
    push %esp
    push %ebx
    push %esp
    push %esi
    push %esp
    push %edi
    push %esp
    lea 40(%esp), %edx
    push %edx
    lea 4(%esp), %edx
    push %edx
    mov 56(%esp), %eax
    push %eax
    push %ecx
    mov 68(%esp), %edx
    push %edx
    mov 76(%esp), %edx
    push %edx
    call _ResolveWorkerStatic__22VirtualCallStubManagerSFPCUcPPPCUcP6ObjectUiP9MachStateP17ArgumentRegisters
    add $24, %esp
    mov 4(%esp), %edi
    mov 12(%esp), %esi
    mov 20(%esp), %ebx
    mov 28(%esp), %ebp
    add $40, %esp
    pop %edx
    pop %ecx
    add $8, %esp
    jmp *%eax
_ResolveWorkerChainLookupAsmStub:
.globl _ResolveWorkerChainLookupAsmStub
    push %edx
    push %ecx
    mov 8(%esp), %edx          /* dispatch token */
    mov (%ecx), %ecx           /* method table of this */
.Lrwcl_loop:
    mov 12(%eax), %eax         /* ResolveCacheElem::pNext */
    test %eax, %eax
    jz .Lrwcl_fail
    cmp (%eax), %ecx           /* pMT */
    jne .Lrwcl_loop
    cmp 4(%eax), %edx          /* token */
    jne .Lrwcl_loop
    subl $1, _g_dispatch_cache_chain_success_counter
    jge .Lrwcl_nopromote
    addl $0x100, _g_dispatch_cache_chain_success_counter
    push %eax
    call _PromoteChainEntry__22VirtualCallStubManagerSFP16ResolveCacheElem
    add $4, %esp
.Lrwcl_nopromote:
    pop %ecx
    pop %edx
    add $8, %esp               /* drop token + siteAddrForRegisterIndirect */
    mov 8(%eax), %eax          /* ResolveCacheElem::target */
    jmp *%eax
.Lrwcl_fail:
    pop %ecx
    pop %edx
    jmp _ResolveWorkerAsmStub
_BackPatchWorkerAsmStub:
.globl _BackPatchWorkerAsmStub
    push %ebp
    mov %esp, %ebp
    push %eax
    push %ebx
    push %ecx
    push %edx
    push %esi
    push %edi
    mov 8(%ebp), %ebx
    push %eax
    push %ebx
    call _BackPatchWorkerStatic__22VirtualCallStubManagerSFPCUcPPPCUc
    add $8, %esp
    pop %edi
    pop %esi
    pop %edx
    pop %ecx
    pop %ebx
    pop %eax
    mov %ebp, %esp
    pop %ebp
    ret

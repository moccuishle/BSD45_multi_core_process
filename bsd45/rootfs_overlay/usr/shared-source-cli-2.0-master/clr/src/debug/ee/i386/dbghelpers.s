/* BSD45: explicit GAS, no guest-cpp macros or // comments. */
.text

.globl _FuncEvalHijack
_FuncEvalHijack:
        push %eax
        call _FuncEvalHijackWorker
        jmp  *%eax

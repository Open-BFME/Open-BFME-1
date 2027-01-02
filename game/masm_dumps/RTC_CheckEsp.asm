.386
.model flat

; Native msvcrt.lib stack.obj compiler machinery, retail 0x009F7502..0x009F7525.
; The member's own label for the failure path is $esperror, at +3.
; The caller's ZF is the input: an ordinary C++ prologue cannot implement
; this entry contract. The failure path also preserves live EAX and EDX.
; It remains assembly and receives zero C++ credit. The ordinary fastcall
; guard-checking sibling of the same member is recovered in
; game/Libraries/Source/CRT/VS2003/RtcStack.cpp; with both owned by source,
; no link needs msvcrt.lib's stack.obj, whose copy of _RTC_CheckStackVars
; would otherwise be a duplicate.
; Open BFME 2 donor (e2e99959): Code/masm_dumps/RTC_CheckEsp.asm.
EXTERN ?_RTC_Failure@@YAXPAXH@Z:PROC

_TEXT SEGMENT
public __RTC_CheckEsp
__RTC_CheckEsp PROC
    jne bad_stack
    ret
bad_stack:
    push ebp
    mov ebp,esp
    sub esp,0
    push eax
    push edx
    push ebx
    push esi
    push edi
    push 0
    push DWORD PTR [ebp+4]
    call ?_RTC_Failure@@YAXPAXH@Z
    pop ecx
    pop ecx
    pop edi
    pop esi
    pop ebx
    pop edx
    pop eax
    mov esp,ebp
    pop ebp
    ret
__RTC_CheckEsp ENDP
_TEXT ENDS
END

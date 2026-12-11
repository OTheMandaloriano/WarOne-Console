OPTION CASEMAP:NONE

EXTERN GarantirReal:PROC
EXTERN g_repasse:QWORD

; Preserva argumentos integer e floating point antes da inicialização lazy do d3d9 real.
THUNK MACRO nome, indice
    PUBLIC nome
nome PROC FRAME
    sub rsp, 0A8h
    .allocstack 0A8h
    .endprolog
    mov QWORD PTR [rsp+20h], rcx
    mov QWORD PTR [rsp+28h], rdx
    mov QWORD PTR [rsp+30h], r8
    mov QWORD PTR [rsp+38h], r9
    movdqu XMMWORD PTR [rsp+40h], xmm0
    movdqu XMMWORD PTR [rsp+50h], xmm1
    movdqu XMMWORD PTR [rsp+60h], xmm2
    movdqu XMMWORD PTR [rsp+70h], xmm3
    movdqu XMMWORD PTR [rsp+80h], xmm4
    movdqu XMMWORD PTR [rsp+90h], xmm5
    call GarantirReal
    mov rcx, QWORD PTR [rsp+20h]
    mov rdx, QWORD PTR [rsp+28h]
    mov r8, QWORD PTR [rsp+30h]
    mov r9, QWORD PTR [rsp+38h]
    movdqu xmm0, XMMWORD PTR [rsp+40h]
    movdqu xmm1, XMMWORD PTR [rsp+50h]
    movdqu xmm2, XMMWORD PTR [rsp+60h]
    movdqu xmm3, XMMWORD PTR [rsp+70h]
    movdqu xmm4, XMMWORD PTR [rsp+80h]
    movdqu xmm5, XMMWORD PTR [rsp+90h]
    add rsp, 0A8h
    jmp QWORD PTR [g_repasse + indice*8]
nome ENDP
ENDM

.code
THUNK Proxy_D3DPERF_BeginEvent, 0
THUNK Proxy_D3DPERF_EndEvent, 1
THUNK Proxy_D3DPERF_GetStatus, 2
THUNK Proxy_D3DPERF_QueryRepeatFrame, 3
THUNK Proxy_D3DPERF_SetMarker, 4
THUNK Proxy_D3DPERF_SetOptions, 5
THUNK Proxy_D3DPERF_SetRegion, 6
THUNK Proxy_DebugSetLevel, 7
THUNK Proxy_DebugSetMute, 8
THUNK Proxy_Direct3DShaderValidatorCreate9, 9
THUNK Proxy_PSGPError, 10
THUNK Proxy_PSGPSampleTexture, 11
THUNK Proxy_Direct3D9EnableMaximizedWindowedModeShim, 12
END

global set_bit
global get_bit

section .text

; void set_bit(unsigned char *value, unsigned char bit)

set_bit:

    push ebp
    mov ebp, esp

    ; obtener direccion del valor
    mov edx, [ebp + 8]

    ; obtener posicion del bit
    movzx ecx, byte [ebp + 12]

    ; crear mascara
    mov eax, 1
    shl eax, cl

    ; activar el bit
    or byte [edx], al

    ; restaurar pila
    mov esp, ebp
    pop ebp

    ret


; unsigned char get_bit(unsigned char value, unsigned char bit)

get_bit:

    push ebp
    mov ebp, esp

    ; obtener valor
    movzx eax, byte [ebp + 8]

    ; obtener posicion del bit
    movzx ecx, byte [ebp + 12]

    ; desplazar el bit
    shr eax, cl

    ; obtener solamente el bit
    and eax, 1

    ; restaurar pila
    mov esp, ebp
    pop ebp

    ret
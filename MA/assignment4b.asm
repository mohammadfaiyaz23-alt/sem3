section .data
    befor_msg db 10,"the elements before transfer are",10,10
    befor_msg_len equ $-befor_msg
    sorce_element db 10,"source elements : "
    sorce_element_len equ $-sorce_element
    destination_elements db 10,"destination elements : "
    destination_elements_len equ $-destination_elements
    after_msg db 10,10,"the elements after transfer",10,10
    after_msg_len equ $-after_msg
    sarr db 10h,11h,12h,13h
    darr times 4 db 0
    space db 32   ; ASCII for space

section .bss
    char_ans resb 2

%macro Print 2
    mov rax, 1
    mov rdi, 1
    mov rsi, %1
    mov rdx, %2
    syscall
%endmacro

%macro Exit 0
    mov rax,60
    mov rdi,0
    syscall
%endmacro

section .text
    global _start
_start:
    Print befor_msg,befor_msg_len
    Print sorce_element,sorce_element_len
    mov rsi,sarr
    call dis_block
    Print destination_elements,destination_elements_len
    mov rsi,darr
    call dis_block
    call BT_NO
    Print after_msg,after_msg_len
    Print sorce_element,sorce_element_len
    mov rsi,sarr
    call dis_block
    Print destination_elements,destination_elements_len
    mov rsi,darr
    call dis_block
    Exit

BT_NO:
    mov rsi,sarr
    mov rdi,darr
    mov rcx,4           
    
    cmp rsi, rdi       
    ja copy_forward     
    jb copy_backward    
    
copy_forward:
    
    mov rcx,4           
forward_loop:
    mov al,[rsi]
    mov [rdi],al
    inc rsi
    inc rdi
    dec rcx
    jnz forward_loop
    ret

copy_backward:
    
    add rsi,3           
    add rdi,3           
    mov rcx,4           
backward_loop:
    mov al,[rsi]
    mov [rdi],al
    std
    rep movsb
    ret

dis_block:
    mov rbp,4
next_num:
    mov al,[rsi]
    push rsi
    call dis_8
    Print space,1
    pop rsi
    inc rsi
    dec rbp
    jnz next_num
    ret

dis_8:
    mov rsi,char_ans+1
    mov rcx,2
    mov rbx,16
next_digit:
    xor rdx,rdx
    div rbx
    cmp dl,9
    jbe add_30
    add dl,07h
add_30:
    add dl,30h
    mov [rsi],dl
    dec rsi
    loop next_digit
    Print char_ans,2
    ret

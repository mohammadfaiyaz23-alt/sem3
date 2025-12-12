section .data    ; This section contains initialized data (constants, messages, and arrays).
    befor_msg db 10, "the elements before transfer are", 10, 10 
    befor_msg_len equ $-befor_msg  
    sorce_element db 10, "source elements : "  
    sorce_element_len equ $-sorce_element 
    destination_elements db 10, "destination elements : "
    destination_elements_len equ $-destination_elements

    after_msg db 10, "the elements after transfer", 10, 10
    after_msg_len equ $-after_msg
    sarr db 10h, 11h, 12h, 13h
    ; Source array initialized with 4 hexadecimal values.
    darr times 4 db 0
    ; Destination array, initialized with 4 zeros.
    space db 32   ; ASCII value for space character 
section .bss ; Uninitialized data section.
    char_ans resb 2 ; Reserve 2 bytes of space for displaying hexadecimal values of elements.
%macro Print 2  ; Macro to print data to the screen 
    mov rax, 1          
    mov rdi, 1          
    mov rsi, %1         
    mov rdx, %2        
    syscall             
%endmacro
%macro Exit 0
    mov rax, 60         
    mov rdi, 0          
    syscall       
%endmacro
section .text   ; This section contains the actual program 
    global _start       ; Declare global label _start (entry point for the program).
_start:                 ; Program entry point.
    Print befor_msg, befor_msg_len
    Print sorce_element, sorce_element_len
    mov rsi, sarr   ; Load the address of the source array (sarr) into the rsi register.
    call dis_block
    Print destination_elements, destination_elements_len
    mov rsi, darr   ; Load the address of the destination array (darr) into the rsi register.
    call dis_block
    
    call BT_NO
    Print after_msg, after_msg_len
    Print sorce_element, sorce_element_len
    mov rsi, sarr    ; Load the address of the source array into the rsi register.
    call dis_block
   
    Print destination_elements, destination_elements_len
    mov rsi, darr   ; Load the address of the destination array into the rsi register.
    call dis_block
    Exit
    
; Function to transfer elements from source array (sarr) to destination array (darr).
BT_NO:
    mov rsi, sarr        ; Load the address of the source array into rsi.
    mov rdi, darr        ; Load the address of the destination array into rdi.
    mov rcx, 4           ; Set the loop counter to 4 (as we have 4 elements).
    cld                  ; Clear direction flag (ensures forward movement of pointers).
    rep movsb            ; Repeat the 'movsb' instruction (copy byte from rsi to rdi) 4 times.
    ret                  ; Return from the function.
; Function to display 4 elements from an array in hexadecimal format.
dis_block:
    mov rbp, 4           ; Set rbp as the loop counter for 4 elements.
next_num:
    mov al, [rsi]        ; Load the current element (byte) into the al register.
    push rsi             ; Save rsi (current array position) on the stack.
    call dis_8           ; Call function to convert and display the current element in hex.  
    Print space, 1       ; Print a space between the displayed hexadecimal values.   
    pop rsi              ; Restore rsi from the stack.   
    inc rsi              ; Move to the next element in the array. 
    dec rbp              ; Decrement the loop counter.
    jnz next_num         ; If rbp is not zero, jump back to 'next_num' to repeat.
    ret                  ; Return from the function.
; Function to convert a byte into a 2-digit hexadecimal string and display it.
dis_8:
    mov rsi, char_ans + 1
    ; Point rsi to the second byte of 'char_ans' (the least significant digit).
    mov rcx, 2           ; Set the loop counter to 2 (we will process 2 hex digits).
    mov rbx, 16          ; Set rbx as the divisor (base 16 for hexadecimal).
next_digit:
    xor rdx, rdx         ; Clear rdx (remainder register).
    div rbx              ; Divide rax by 16 (hexadecimal conversion), remainder in dl.
    cmp dl, 9            ; Check if the remainder (digit) is less than or equal to 9.
    jbe add_30           ; If yes, add 30h to convert it to an ASCII digit (0-9).
    add dl, 07h          ; If greater than 9, add 07h to convert it to an ASCII letter (A-F).
add_30:
    add dl, 30h          ; Convert to ASCII character.
    mov [rsi], dl        ; Store the ASCII character in 'char_ans'.
    dec rsi              ; Move to the next (more significant) character position.
    loop next_digit      ; Repeat for the next digit.
    Print char_ans, 2    ; Print the 2-digit hexadecimal value.
    ret                  ; Return from the function.

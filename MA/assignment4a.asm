section .data    
    befor_msg db 10, "the elements before transfer are", 10, 10
    befor_msg_len equ $-befor_msg
    ; Message to display before element transfer, and its length.

    sorce_element db 10, "source elements : "
    sorce_element_len equ $-sorce_element
    ; Message to display before source elements, and its length.

    destination_elements db 10, "destination elements : "
    destination_elements_len equ $-destination_elements
    ; Message to display before destination elements, and its length.

    after_msg db 10, 10, "the elements after transfer", 10, 10
    after_msg_len equ $-after_msg
    ; Message to display after element transfer, and its length.

    sarr db 10h, 11h, 12h, 13h
    ; Source array initialized with hexadecimal values.

    darr times 4 db 0
    ; Destination array initialized with 4 bytes, all set to 0.

    space db 32
    ; ASCII value for space (used when printing).

section .bss
    char_ans resb 2
    ; Buffer to store two hexadecimal digits.

%macro Print 2  
    ; Macro to print a message. 
    mov rax, 1          ; sys_write system call (1 = write).
    mov rdi, 1          ; File descriptor 1 (stdout).
    mov rsi, %1         ; Address of the data to print.
    mov rdx, %2         ; Length of the data.
    syscall             ; Perform system call.
%endmacro

%macro Exit 0  
    ; Macro to exit the program.
    mov rax, 60         ; sys_exit system call (60 = exit).
    mov rdi, 0          ; Exit code 0 (successful termination).
    syscall
%endmacro

section .text
    global _start
_start:
    Print befor_msg, befor_msg_len
    ; Print the message indicating the elements before transfer.

    Print sorce_element, sorce_element_len
    ; Print the "source elements" message.

    mov rsi, sarr  ; Load the address of the source array into RSI.
    call dis_block ; Call the function to display the source array in hexadecimal.

    Print destination_elements, destination_elements_len
    ; Print the "destination elements" message.

    mov rsi, darr  ; Load the address of the destination array into RSI.
    call dis_block ; Call the function to display the destination array in hexadecimal.

    call BT_NO     ; Call the function to transfer elements from source to destination.

    Print after_msg, after_msg_len
    ; Print the message indicating the elements after transfer.

    Print sorce_element, sorce_element_len
    ; Print the "source elements" message again.

    mov rsi, sarr  ; Load the address of the source array into RSI.
    call dis_block ; Display the source array in hexadecimal again.

    Print destination_elements, destination_elements_len
    ; Print the "destination elements" message again.

    mov rsi, darr  ; Load the address of the destination array into RSI.
    call dis_block ; Display the destination array in hexadecimal (after transfer).

    Exit
    ; Exit the program.

BT_NO:
    ; Function to transfer elements from the source array (sarr) to the destination array (darr).
    mov rsi, sarr  ; Load the address of the source array into RSI.
    mov rdi, darr  ; Load the address of the destination array into RDI.
    mov rcx, 4     ; Set loop counter to 4 (size of the array).

    cmp rsi, rdi   ; Compare the addresses of the source and destination arrays.
    ja copy_forward   ; If the source address is greater than the destination address, copy forward.
    jb copy_backward  ; If the source address is less than the destination address, copy backward.

copy_forward:
    mov rcx, 4     ; Set loop counter to 4 (size of the array).
forward_loop:
    mov al, [rsi]  ; Load a byte from the source array into AL.
    mov [rdi], al  ; Store the byte from AL into the destination array.
    inc rsi        ; Increment the source pointer (RSI).
    inc rdi        ; Increment the destination pointer (RDI).
    dec rcx        ; Decrement the loop counter.
    jnz forward_loop  ; If the counter is not zero, jump to forward_loop and repeat.
    ret

copy_backward:
    ; Function to transfer elements backward in case of overlapping memory regions.
    add rsi, 3     ; Move the source pointer to the last element.
    add rdi, 3     ; Move the destination pointer to the last element.
    mov rcx, 4     ; Set loop counter to 4 (size of the array).
backward_loop:
    mov al, [rsi]  ; Load a byte from the source array into AL.
    mov [rdi], al  ; Store the byte from AL into the destination array.
    dec rsi        ; Decrement the source pointer (RSI).
    dec rdi        ; Decrement the destination pointer (RDI).
    dec rcx        ; Decrement the loop counter.
    jnz backward_loop  ; If the counter is not zero, jump to backward_loop and repeat.
    ret

dis_block:
    ; Function to display array elements in hexadecimal format.
    mov rbp, 4  ; Set the loop counter to 4 (number of elements in the array).
next_num:
    mov al, [rsi]  ; Load the current element from the source array into AL.
    push rsi       ; Save the source pointer (RSI) on the stack.
    call dis_8     ; Call the function to display the element in hexadecimal.
    Print space, 1 ; Print a space between elements.
    pop rsi        ; Restore the source pointer (RSI) from the stack.
    inc rsi        ; Move to the next element in the array.
    dec rbp        ; Decrement the loop counter.
    jnz next_num   ; If the counter is not zero, repeat the loop.
    ret

dis_8:
    ; Function to convert a byte to a two-digit hexadecimal value.
    mov rsi, char_ans + 1  ; Point to the second byte of the buffer (for the second hex digit).
    mov rcx, 2             ; Set the loop counter to 2 (for two hex digits).
    mov rbx, 16            ; Set the divisor to 16 (for hexadecimal conversion).
next_digit:
    xor rdx, rdx   ; Clear the remainder.
    div rbx        ; Divide AL by 16 (store quotient in AL, remainder in DL).
    cmp dl, 9      ; Check if the remainder is a decimal digit (0-9).
    jbe add_30     ; If the remainder is less than or equal to 9, jump to add_30.
    add dl, 07h    ; If the remainder is greater than 9, adjust for hexadecimal letters (A-F).
add_30:
    add dl, 30h    ; Convert the digit to an ASCII character.
    mov [rsi], dl  ; Store the character in the buffer.
    dec rsi        ; Move to the previous position in the buffer.
    loop next_digit  ; Repeat the loop for the next hex digit.
    Print char_ans, 2  ; Print the two-digit hexadecimal value.
    ret

section .data    ; In this section we initialize data values (constant and variable data)
    befor_msg db 10,"the elements before transfer are",10,10
    befor_msg_len equ $-befor_msg
    sorce_element db 10,"source elements : "
    sorce_element_len equ $-sorce_element
    destination_elements db 10,"destination elements : "
    destination_elements_len equ $-destination_elements
    after_msg db 10,"the elements after transfer",10,10
    after_msg_len equ $-after_msg
    sarr db 10h,11h,12h,13h  ; Initialize source array with hexadecimal values
    darr times 4 db 0 ; Initialize destination array of 4 elements with zeros

    space db 32   ; ASCII for space

section .bss    ; In this section we reserve memory, but don't initialize it
    char_ans resb 2 ; Reserve 2 bytes for storing the result of a hexadecimal to string conversion

%macro Print 2      ; Macro to print messages
    mov rax, 1      ; sys_write system call
    mov rdi, 1      ; File descriptor 1 is for stdout (print to screen)
    mov rsi, %1     ; First argument is the address of the message to be printed
    mov rdx, %2     ; Second argument is the length of the message
    syscall         ; Invoke the system call to print
%endmacro

%macro Exit 0       ; Macro to terminate the program
    mov rax,60      ; sys_exit system call
    mov rdi,0       ; Exit code 0
    syscall         ; Invoke system call to terminate the program
%endmacro

section .text       ; In this section we write the program (this is the entry point)
    global _start   ; Declare global symbol _start (entry point for the program)
_start:             ; Main code starts here
    Print befor_msg,befor_msg_len
    Print sorce_element,sorce_element_len
    mov rsi,sarr    ; Move the address of the source array (sarr) into rsi register
    call dis_block  ; Call function to display elements of source array

    Print destination_elements,destination_elements_len

    mov rsi,darr    ; Move the address of the destination array (darr) into rsi register
    call dis_block  ; Call function to display elements of destination array

    call BT_NO      ; Call the function that will transfer elements from source to destination

    Print after_msg,after_msg_len
     Print sorce_element,sorce_element_len
    mov rsi,sarr    ; Move the address of the source array into rsi register
    call dis_block  ; Call function to display elements of source array again

    Print destination_elements,destination_elements_len

    mov rsi,darr    ; Move the address of the destination array into rsi register
    call dis_block  ; Call function to display elements of destination array after transfer

    Exit            ; Terminate the program

; Function to transfer elements from source array to destination array
BT_NO:
    mov rsi,sarr    ; Load address of source array into rsi
    mov rdi,darr    ; Load address of destination array into rdi
    mov rcx,4       ; Set the loop counter to 4 (since we have 4 elements)
back:
    mov al,[rsi]    ; Move the value pointed by rsi (current source element) into al register
    mov [rdi],al    ; Move the value in al into the location pointed by rdi (destination element)
    inc rsi         ; Increment rsi to point to the next source element
    inc rdi         ; Increment rdi to point to the next destination element
    dec rcx         ; Decrement the loop counter
    jnz back        ; If rcx is not zero, jump back to 'back' label to repeat the process
    ret             ; Return from the function

; Function to display 4 elements from an array in hexadecimal format
dis_block:
    mov rbp,4       ; Set rbp as the loop counter for 4 elements
next_num:
    mov al,[rsi]    ; Move the current element of the array (pointed by rsi) into al register
    push rsi        ; Save rsi on the stack
    call dis_8      ; Call function to convert the byte to a 2-digit hexadecimal string
    Print space,1   ; Print a space between numbers
    pop rsi         ; Restore rsi from the stack
    inc rsi         ; Increment rsi to point to the next element
    dec rbp         ; Decrement the loop counter
    jnz next_num    ; If rbp is not zero, jump back to 'next_num' to repeat the process
    ret             ; Return from the function

; Function to convert a byte into a 2-digit hexadecimal string and store it in char_ans
dis_8:
    mov rsi,char_ans+1  ; Set rsi to point to the second byte of char_ans (rightmost hex digit)
    mov rcx,2           ; Set loop counter to 2 (we will process 2 digits)
    mov rbx,16          ; Set base to 16 (hexadecimal)
next_digit:
    xor rdx,rdx         ; Clear rdx to store the remainder
    div rbx             ; Divide rax by 16 (rbx), quotient in al, remainder in dl
    cmp dl,9            ; Check if remainder is less than or equal to 9
    jbe add_30          ; If yes, convert to ASCII digit (0-9)
    add dl,07h          ; Otherwise, convert to ASCII letter (A-F)
add_30:
    add dl,30h          ; Convert digit to ASCII
    mov [rsi],dl        ; Store the converted character in char_ans
    dec rsi             ; Move to the next character position
    loop next_digit     ; Repeat for the next digit
    Print char_ans,2    ; Print the 2-digit hexadecimal value
    ret                 ; Return from the function

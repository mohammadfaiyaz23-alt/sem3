section    .data    ;in this section we initiliaze all the value

pmsg	db	10,"This is my First Program",10,10
pmsg_len	equ	$-pmsg

%macro  Print   2   ;this operation is used to print the vlaue of variables
	mov   rax, 1
	mov   rdi, 1
	mov   rsi, %1
	mov   rdx, %2
	syscall         ;syscall is used to change the flow of program
%endmacro

%macro	Exit	0
	mov  rax, 60 ;this is used to exit the program
	mov  rdi, 0 ;this is to show the status of program that is exited perfectly
	syscall
%endmacro

section    .text    ;in this section we write our program this is the entry point  of the program
	global   _start ;this is used to acces the start function
_start:     ;our main code start from hear 
	Print	pmsg, pmsg_len      ;here we are calling print function to print the value of pmsg
	
Exit        ;here exit function is called to terminate the program




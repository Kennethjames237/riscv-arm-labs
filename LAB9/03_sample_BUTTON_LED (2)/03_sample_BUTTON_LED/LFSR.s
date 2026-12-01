		 AREA    LFSR_CODE, CODE, READONLY
			 
lfsr_step  PROC
		EXPORT lfsr_step
		push{r4-r7,LR}
		AND r3, r0, #0x1 ; r3 contains the LSB
		
		MOV r4, #0x1 ; r4 use to test where is the tap and after LSL 
		MOV r5, #0 ; increament
loop	TST r1, r4  ; looking for the 1 on the tap stored in r1
		BNE compute
		LSL r4, r4, #1
		ADD r5, r5, #1
		CMP r5, #7
		BEQ finish
		BNE loop


compute
        MOV r7, #0x1
        LSL r7, r7, r5       ; Create mask for current position

        AND r7, r0, r7       ; Extract corresponding bit from current_state
        LSR r7, r7, r5       ; Move extracted bit to position 0

        EOR r6, r6, r7       ; XOR with accumulated feedback

        ADD r5, r5, #1
        LSL r4, r4, #1
        CMP r5, #8
        BEQ finish
        BNE loop
		 
finish	 

		LSR r0, r0, #1
		LSL r6, r6, #7
		ORR r0, r0, r6
		pop {r4-r7,PC}
		
		 ENDP
		  
		 END
    .syntax unified
    .cpu cortex-m7
    .thumb

    .text
    .global funcion
    .type   funcion, %function
    .thumb_func

funcion:
    push {r4}
	push {r3}

	//POS X
	ldrb r4,[r0,#0] //Coger el elemento 0 del array
	ldr r3,=posx
	strb r4,[r3]  //Guardar byte en posx

	//POS Y
	ldrb r4,[r0,#1] //Coger el elemento 1 del array
	ldr r3,=posy
	strb r4,[r3]  //Guardar byte en posy

	//BOT C
	ldrb r4,[r0,#5] //Coger el elemento 5 del array
	ldr r3,=botC
	and r4,r4,#2   // and logico de r4 y 00000010   //r4 = r4 and #2
	lsr r4,r4,#1   // r4 = r4 >> 1
	strb r4,[r3]  //Guardar byte en botC

	//BOT Z
	ldrb r4,[r0,#5] //Coger el elemento 5 del array
	ldr r3,=botZ
	and r4,r4,#1  //r4 = r4 and #1
	strb r4,[r3]  //Guardar byte en botZ

	//ACCEL X
	ldrb r4,[r0,#2] //Coger el elemento 2 del array
	lsl r4,r4, #2  // r4 = r4 << 2
	ldrb r3,[r0,#5] //Coger el elemento 5 del array
	and r3,r3,#12  //r3 = r3 & 12 = 00001100b
	lsr r3,r3,#2
	add r4,r4,r3 // r4 = r4 + r3
	ldr r3,=accelx
	strh r4,[r3]  //Guardar half_word en accel_x

	//ACCEL Y
	ldrb r4,[r0,#3] //Coger el elemento 3 del array
	lsl r4,r4, #2  // r4 = r4 << 2
	ldrb r3,[r0,#5] //Coger el elemento 5 del array
	and r3,r3,#48  //r3 = r3 & 48 = 00110000b
	lsr r3,r3,#4
	add r4,r4,r3 // r4 = r4 + r3
	ldr r3,=accely
	strh r4,[r3]  //Guardar half_word en accel_y

	//ACCEL Z
	ldrb r4,[r0,#4] //Coger el elemento 4 del array
	lsl r4,r4, #2  // r4 = r4 << 2
	ldrb r3,[r0,#5] //Coger el elemento 5 del array
	and r3,r3,#192  //r3 = r3 & 192 = 11000000b
	lsr r3,r3,#6
	add r4,r4,r3 // r4 = r4 + r3
	ldr r3,=accelz
	strh r4,[r3]  //Guardar half_word en accel_z

	pop {r3}
	pop {r4}
	bx lr
.ltorg
	nop

.end

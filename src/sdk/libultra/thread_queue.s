.set noreorder
.set noat
.set gp=64
.text

# Insert after all threads of equal or higher priority.
.globl __osEnqueueThread
__osEnqueueThread:
    lw $t8, 0($a0)
    lw $t7, 4($a1)
    or $t9, $a0, $zero
    lw $t6, 4($t8)
    slt $at, $t6, $t7
    bnez $at, .Linsert
    nop
.Lsearch:
    or $t9, $t8, $zero
    lw $t8, 0($t8)
    lw $t6, 4($t8)
    slt $at, $t6, $t7
    beqz $at, .Lsearch
    nop
.Linsert:
    lw $t8, 0($t9)
    sw $t8, 0($a1)
    sw $a1, 0($t9)
    jr $ra
    sw $a0, 8($a1)

.globl __osPopThread
__osPopThread:
    lw $v0, 0($a0)
    lw $t9, 0($v0)
    jr $ra
    sw $t9, 0($a0)

.globl __osDispatchThread
__osDispatchThread:
    lui $a0, %hi(D_801460F8)
    jal __osPopThread
    addiu $a0, $a0, %lo(D_801460F8)
    lui $at, %hi(D_80146100)
    sw $v0, %lo(D_80146100)($at)
    li $t0, 4
    sh $t0, 16($v0)
    or $k0, $v0, $zero

    # Apply the global interrupt mask to the saved status register.
    lui $t0, %hi(D_80145DB0)
    lw $k1, 0x118($k0)
    addiu $t0, $t0, %lo(D_80145DB0)
    lw $t0, 0($t0)
    lui $at, 0xffff
    andi $t1, $k1, 0xff00
    ori $at, $at, 0xff
    andi $t0, $t0, 0xff00
    and $t1, $t1, $t0
    and $k1, $k1, $at
    or $k1, $k1, $t1
    mtc0 $k1, $12

    ld $k1, 0x108($k0)
    ld $at, 0x20($k0)
    ld $v0, 0x28($k0)
    mtlo $k1
    ld $k1, 0x110($k0)
    .irp reg,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25
    ld $\reg, 0x18+8*\reg($k0)
    .endr
    ld $gp, 0xe8($k0)
    mthi $k1
    ld $sp, 0xf0($k0)
    ld $fp, 0xf8($k0)
    ld $ra, 0x100($k0)
    lw $k1, 0x11c($k0)
    mtc0 $k1, $14
    lw $k1, 0x18($k0)
    beqz $k1, .Lmask
    nop
    lw $k1, 0x12c($k0)
    ctc1 $k1, $31
    .irp pair,0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30
    ldc1 $f\pair, 0x130+4*\pair($k0)
    .endr
.Lmask:
    # Translate the saved RCP mask to MI interrupt commands.
    lw $k1, 0x128($k0)
    lui $k0, %hi(D_80145DB0)
    addiu $k0, $k0, %lo(D_80145DB0)
    lw $k0, 0($k0)
    srl $k0, $k0, 16
    and $k1, $k1, $k0
    sll $k1, $k1, 1
    lui $k0, %hi(D_auto_80075C90)
    addiu $k0, $k0, %lo(D_auto_80075C90)
    addu $k1, $k1, $k0
    lhu $k1, 0($k1)
    lui $k0, 0xa430
    addiu $k0, $k0, 12
    sw $k1, 0($k0)
    .rept 4
    nop
    .endr
    eret

.globl __osCleanupThread
__osCleanupThread:
    jal osDestroyThread
    or $a0, $zero, $zero
    nop
    nop

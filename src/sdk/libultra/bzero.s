.set noreorder
.set noat
.text
.globl bzero
bzero:
    slti $at, $a1, 12
    bnez $at, .Ltail
    negu $v1, $a0

    # Clear the leading partial word before using aligned stores.
    andi $v1, $v1, 3
    beqz $v1, .Lblocks
    subu $a1, $a1, $v1
    swl $zero, 0($a0)
    addu $a0, $a0, $v1
.Lblocks:
    li $at, -32
    and $a3, $a1, $at
    beqz $a3, .Lwords
    subu $a1, $a1, $a3
    addu $a3, $a3, $a0
.Lblock:
    addiu $a0, $a0, 32
    .irp offset,32,28,24,20,16,12,8
    sw $zero, -\offset($a0)
    .endr
    bne $a0, $a3, .Lblock
    sw $zero, -4($a0)
.Lwords:
    li $at, -4
    and $a3, $a1, $at
    beqz $a3, .Ltail
    subu $a1, $a1, $a3
    addu $a3, $a3, $a0
.Lword:
    addiu $a0, $a0, 4
    bne $a0, $a3, .Lword
    sw $zero, -4($a0)
.Ltail:
    blez $a1, .Ldone
    nop
    addu $a1, $a1, $a0
.Lbyte:
    addiu $a0, $a0, 1
    bne $a0, $a1, .Lbyte
    sb $zero, -1($a0)
.Ldone:
    jr $ra
    nop
    .balign 16

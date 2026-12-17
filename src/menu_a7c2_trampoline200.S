.syntax unified
.thumb

.global a7c2_evq_push_trampoline
.global a7c2_orig_evq_push
.hidden a7c2_evq_push_trampoline
.hidden a7c2_orig_evq_push

@ Hook at libObj.so + 0x008987ff (EventQueue::push(void *queue, void *ev)) FW 2.00.
@ Patch site = 0x05d00000 + 0x008987fe = 0x065987fe, orig bytes 90b583b000af04467960.
.thumb_func
a7c2_evq_push_trampoline:
    b.w a7c2_evq_push_hook

.thumb_func
a7c2_orig_evq_push:
    push {r4, r7, lr}
    sub sp, #12
    add r7, sp, #0
    mov r4, r0
    str r1, [r7, #4]
    ldr pc, .L_ret_evq_push

.align 2
.L_ret_evq_push:
    .word 0x05d00000 + 0x00898809

.section .note.GNU-stack,"",%progbits
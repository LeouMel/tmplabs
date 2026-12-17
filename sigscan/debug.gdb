set pagination off
break find_sig.compare
run
info registers rdi rsi rdx rcx r9 r10
x/6xb $rdx
x/10xb $rdi
stepi
info registers rax rip
condition 1 $r9 == 2 && $r10 == 2
continue
info registers r9 r10
x/1xb $r8+$r10
x/1xb $rdx+$r10
condition 1 $r9 == 4 && $r10 == 5
continue
info registers r9 r10
disable 1
continue

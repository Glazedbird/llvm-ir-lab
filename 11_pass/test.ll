define i32 @sum(i32 %n) {
entry:
  br label %loop

loop:
  %i.0 = phi i32 [ 0, %entry ], [ %i_next, %body ]
  %s.0 = phi i32 [ 0, %entry ], [ %s_value1, %body ]
  %compare = icmp slt i32 %i.0, %n
  br i1 %compare, label %body, label %exit

body:
  %s_value1 = add i32 %s.0, %i.0
  %i_next = add i32 %i.0, 1
  br label %loop

exit:
  ret i32 %s.0
}
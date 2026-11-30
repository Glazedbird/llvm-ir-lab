define i32 @test(i32 %x) {
entry:
    %a = add i32 %x, 0
    %b = mul i32 %a, %a
    %c = add i32 %a, %b
    ret i32 %c
}
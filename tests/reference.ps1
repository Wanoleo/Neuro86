# Independent integer reference. Emits fixed-order gate epoch fixtures.
$tables = '0001','0111','1110','1000','0110'
for ($gate=0; $gate -lt 5; $gate++) {
    $w=0
    $v=0
    $b=0
    for ($epoch=1; $epoch -le 100; $epoch++) {
        $miss=0
        foreach ($i in 0..3) {
            $x=$i -shr 1
            $y=$i -band 1
            $delta=[int]::Parse($tables[$gate][$i]) - [int](($w*$x+$v*$y+$b) -ge 0)
            $w+=$delta*$x
            $v+=$delta*$y
            $b+=$delta
            $miss+=[Math]::Abs($delta)
        }
        $pred=-join (0..3 | ForEach-Object { [int](($w*($_ -shr 1)+$v*($_ -band 1)+$b) -ge 0) })
        "$gate $epoch $miss $w $v $b $pred"
        if (!$miss) {break}
    }
}

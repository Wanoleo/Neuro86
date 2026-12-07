# Fixed signed 2D fixtures. Coordinates are unique across both splits.
$train=@(@(-8,-4,0),@(7,2,1),@(2,-5,0),@(-2,6,1),@(-3,1,0),@(4,-1,1),@(0,-3,0),@(0,4,1))
$test=@(@(-8,1,0),@(8,-1,1),@(-1,-2,0),@(2,2,1),@(1,-4,0),@(-1,5,1))
$w=0
$v=0
$b=0
for ($epoch=1;$epoch -le 100;$epoch++) {
    $miss=0
    foreach ($p in $train) {
        $d=$p[2]-[int](($b+$w*$p[0]+$v*$p[1]) -ge 0)
        $w+=$d*$p[0]
        $v+=$d*$p[1]
        $b+=$d
        $miss+=[math]::Abs($d)
    }
    if (!$miss) {break}
}
foreach ($p in $test) {
    $s=$b+$w*$p[0]+$v*$p[1]
    "$($p[0]) $($p[1]) $($p[2]) $s $([int]($s -ge 0))"
}

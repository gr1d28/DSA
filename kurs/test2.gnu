#!/usr/bin/gnuplot
set termoption enhanced
set terminal svg size 1300,600 font "Arial, 16"
set output "add.svg"
set style line 1 lc rgb "0xDC143C" lt 1 lw 4 pt 9 ps 1
set border lw 2
set grid
set key top left
set xlabel "Количество элементов"
set ylabel "Время выполнения, с" rotate by 90
set xtics 50
set ytics 0.1
set mxtics
set format x "%6.0f"
set format y "%.6f"
plot "test2.dat" using 1:2 title "NODE ADD" with linespoints ls 1
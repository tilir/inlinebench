set terminal pngcairo size 1000,600
set output 'mix-latency.png'
set title 'Inlining mix at multiple call sites'
set xlabel 'Static call sites'
set ylabel 'Time per mix (ns, lower is better)'
set logscale x 2
set xtics ('16' 16, '64' 64, '128' 128, '256' 256, '512' 512, '1024' 1024)
set xrange [12:1400]
set grid ytics
set key top left
plot 'timings.tsv' using 1:2 with linespoints lw 2 pt 7 lc rgb '#1769aa' title 'Forced inline', \
     '' using 1:3 with linespoints lw 2 pt 5 lc rgb '#b44923' title 'Out of line'

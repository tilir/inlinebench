set terminal pngcairo size 1000,600
set output 'inline-speedup.png'
set title 'Inlining an empty call and a Fisher-Yates shuffle'
set xlabel 'Array size'
set ylabel 'Latency reduction with inline (%)'
set xtics ('empty' 0, '2' 2, '3' 3, '4' 4, '5' 5, '6' 6, '7' 7, '8' 8, '9' 9, '10' 10)
set xrange [-0.3:10.3]
set grid ytics
set key top right
set bars 0.6
plot 0 with lines lc rgb '#777777' notitle, \
     'timings.tsv' using 1:4:5:6 with yerrorbars pt 0 lc rgb '#1769aa' title 'Run min–max', \
     '' using 1:4 with linespoints lw 2 pt 7 lc rgb '#1769aa' title 'From median timings'

set output 'inline-speedup-shuffle.png'
set title 'Inlining a Fisher-Yates shuffle'
set xtics 2,1,10
set xrange [1.7:10.3]
plot 0 with lines lc rgb '#777777' notitle, \
     'timings.tsv' using ($1 > 0 ? $1 : 1/0):4:5:6 with yerrorbars pt 0 lc rgb '#1769aa' title 'Run min–max', \
     '' using ($1 > 0 ? $1 : 1/0):4 with linespoints lw 2 pt 7 lc rgb '#1769aa' title 'From median timings'

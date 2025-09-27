set terminal png size 800,600
set output 'output/plot.png'
set title 'Average Time Spent vs Number of Tellers (Single Queue)'
set xlabel 'Number of Tellers'
set ylabel 'Average Wait Time (minutes)'
set grid
plot 'output/data.dat' using 1:2 with linespoints title 'Avg Wait Time'

CC = gcc
CFLAGS = -Wall -Iinclude
SRC = src/main.c src/queue.c src/events.c
OBJ = $(SRC:.c=.o)
BIN = bin/qSim

OUTPUT_DIR = output
PLOT_SCRIPT = plot/plot.gp
DATA_FILE = $(OUTPUT_DIR)/data.dat
PLOT_FILE = $(OUTPUT_DIR)/plot.png

all: $(BIN)

$(BIN): $(OBJ)
	@mkdir -p bin
	$(CC) $(CFLAGS) -o $(BIN) $(OBJ) -lm

run: $(BIN)
	@mkdir -p $(OUTPUT_DIR)
	@echo "Running simulation with arguments: $(ARGS)"
	@FILE=$(OUTPUT_DIR)/output_$(shell echo $(ARGS) | sed 's/ /_/g').txt; \
	echo "Saving output to $$FILE"; \
	$(BIN) $(ARGS) | tee $$FILE

data: $(BIN)
	@mkdir -p $(OUTPUT_DIR)
	@echo "#Tellers AvgTime" > $(DATA_FILE)
	@for t in 1 2 3 4 5 6 7 8; do \
		echo "Running with $$t tellers"; \
		avg=`$(BIN) 100 $$t 60 2.3 | grep "Average wait time" | awk '{print $$4}'`; \
		echo "$$t $$avg" >> $(DATA_FILE); \
	done
	@echo "Data file generated: $(DATA_FILE)"

plot: data
	@mkdir -p plot
	@echo "set terminal png size 800,600" > $(PLOT_SCRIPT)
	@echo "set output '$(PLOT_FILE)'" >> $(PLOT_SCRIPT)
	@echo "set title 'Average Time Spent vs Number of Tellers (Single Queue)'" >> $(PLOT_SCRIPT)
	@echo "set xlabel 'Number of Tellers'" >> $(PLOT_SCRIPT)
	@echo "set ylabel 'Average Wait Time (minutes)'" >> $(PLOT_SCRIPT)
	@echo "set grid" >> $(PLOT_SCRIPT)
	@echo "plot '$(DATA_FILE)' using 1:2 with linespoints title 'Avg Wait Time'" >> $(PLOT_SCRIPT)
	gnuplot $(PLOT_SCRIPT)
	@echo "Plot generated: $(PLOT_FILE)"

clean:
	rm -f src/*.o
	rm -f $(BIN)

.PHONY: all run data plot clean
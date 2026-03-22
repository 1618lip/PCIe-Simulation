CC = gcc
CFLAGS = -Iinclude
OBJ = src/main.o src/tlp.o src/device.o

pcie_sim: $(OBJ)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) pcie_sim
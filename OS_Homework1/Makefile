
# Programın adı
TARGET = simulator
# Derleyici ve derleme seçenekleri
CC = gcc
CFLAGS = -Wall -Wextra -g -Wno-unused-parameter
# Hedefler
all: $(TARGET)
# Ana programın derlenmesi
$(TARGET): OS_HWCode1.c
	$(CC) $(CFLAGS) -o $(TARGET) OS_HWCode1.c
# Temizlik için hedef
clean:
	rm -f $(TARGET)
SJF:
	./$(TARGET) SJF process.txt	
PRIO:
	./$(TARGET) PRIO process.txt		
FCFS:
	./$(TARGET) FCFS process.txt		
	

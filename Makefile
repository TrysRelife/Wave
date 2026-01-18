CC=gcc

SRC=src/main.c

general:
	$(CC) $(SRC) -o Wave -ldl -lpthread -lm -lasound -lpulse

clean:
	$(RM) Wave

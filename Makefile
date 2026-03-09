CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

all: categorize search_file

categorize: categorize.c
	$(CC) $(CFLAGS) -o $@ $<

search_file: search_file.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f categorize search_file

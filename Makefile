build:
	gcc -Wall -g main.c functions.c -o search_index
clean:
	rm -f search_index
run:
	./search_index

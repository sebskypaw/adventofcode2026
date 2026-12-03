build: $(DAY).c
	$(CC) $(DAY).c -o $(DAY)

debug: $(DAY).c
	$(CC) $(DAY).c -g -o $(DAY)

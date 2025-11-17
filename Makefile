CLAGS = -02 -g -Wall
LDFLAGS = -lm

programs = sobel accuracy

all: $(programs)


sobel: sobel-serial.c 
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

accuracy: PFOM.c 
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	-rm -f $(programs)